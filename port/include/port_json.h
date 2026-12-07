/* Minimal JSON reader of plugin.json and the texture pack manifests (shims/host_gameplay.c, tools/wasm_host_texpack.c). */
#ifndef PORT_JSON_H
#define PORT_JSON_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ---- minimal JSON (objects, arrays, strings, numbers, true/false/null) ---- */
typedef enum { J_NULL, J_BOOL, J_NUM, J_STR, J_ARR, J_OBJ } JKind;
typedef struct JVal {
    JKind kind;
    double num;
    char *str;            /* J_STR value; object member key in `key` */
    char *key;
    struct JVal *child;   /* first element / member */
    struct JVal *next;
} JVal;

typedef struct { const char *p, *end; int err; } JIn;

static inline void jfree(JVal *v) {
    while (v) {
        JVal *n = v->next;
        jfree(v->child);
        free(v->str); free(v->key); free(v);
        v = n;
    }
}

static inline void jws(JIn *in) { while (in->p < in->end && (*in->p == ' ' || *in->p == '\t' || *in->p == '\n' || *in->p == '\r')) in->p++; }

static inline char *jstr(JIn *in) {
    size_t cap = 16, n = 0;
    char *s;
    if (in->p >= in->end || *in->p != '"') { in->err = 1; return 0; }
    in->p++;
    if (!(s = malloc(cap))) { in->err = 1; return 0; }
    while (in->p < in->end && *in->p != '"') {
        char c = *in->p++;
        if (c == '\\') {
            if (in->p >= in->end) break;
            c = *in->p++;
            switch (c) {
            case 'n': c = '\n'; break;
            case 't': c = '\t'; break;
            case 'r': c = '\r'; break;
            case 'b': c = '\b'; break;
            case 'f': c = '\f'; break;
            case 'u': /* keep ASCII only; others become '?' */
                if (in->end - in->p < 4) { in->err = 1; free(s); return 0; }
                { unsigned v = (unsigned)strtoul((char[5]){in->p[0], in->p[1], in->p[2], in->p[3], 0}, 0, 16);
                  c = v < 0x80 ? (char)v : '?'; }
                in->p += 4;
                break;
            default: break;  /* \" \\ \/ */
            }
        }
        if (n + 1 >= cap) { char *t = realloc(s, cap *= 2); if (!t) { free(s); in->err = 1; return 0; } s = t; }
        s[n++] = c;
    }
    if (in->p >= in->end) { free(s); in->err = 1; return 0; }
    in->p++;
    s[n] = 0;
    return s;
}

static inline JVal *jval(JIn *in, int depth) {
    JVal *v;
    jws(in);
    if (in->p >= in->end || depth > 32 || !(v = calloc(1, sizeof *v))) { in->err = 1; return 0; }
    if (*in->p == '{' || *in->p == '[') {
        int obj = *in->p == '{';
        JVal **tail = &v->child;
        v->kind = obj ? J_OBJ : J_ARR;
        in->p++;
        jws(in);
        if (in->p < in->end && *in->p == (obj ? '}' : ']')) { in->p++; return v; }
        for (;;) {
            char *key = 0;
            JVal *e;
            if (obj) {
                jws(in);
                if (!(key = jstr(in))) break;
                jws(in);
                if (in->p >= in->end || *in->p++ != ':') { free(key); in->err = 1; break; }
            }
            if (!(e = jval(in, depth + 1))) { free(key); break; }
            e->key = key;
            *tail = e; tail = &e->next;
            jws(in);
            if (in->p < in->end && *in->p == ',') { in->p++; continue; }
            if (in->p < in->end && *in->p == (obj ? '}' : ']')) { in->p++; return v; }
            in->err = 1;
            break;
        }
        jfree(v);
        return 0;
    }
    if (*in->p == '"') { v->kind = J_STR; if (!(v->str = jstr(in))) { free(v); return 0; } return v; }
    if (in->end - in->p >= 4 && !strncmp(in->p, "true", 4)) { v->kind = J_BOOL; v->num = 1; in->p += 4; return v; }
    if (in->end - in->p >= 5 && !strncmp(in->p, "false", 5)) { v->kind = J_BOOL; in->p += 5; return v; }
    if (in->end - in->p >= 4 && !strncmp(in->p, "null", 4)) { in->p += 4; return v; }
    {
        char buf[64]; size_t n = 0; char *e;
        while (in->p < in->end && n < sizeof buf - 1 && strchr("+-0123456789.eE", *in->p)) buf[n++] = *in->p++;
        buf[n] = 0;
        v->num = strtod(buf, &e);
        if (!n || *e) { free(v); in->err = 1; return 0; }
        v->kind = J_NUM;
        return v;
    }
}

static inline JVal *jparse(const char *text, size_t len) {
    JIn in = { text, text + len, 0 };
    JVal *v = jval(&in, 0);
    jws(&in);
    if (v && (in.err || in.p != in.end)) { jfree(v); v = 0; }
    return v;
}

static inline const JVal *jget(const JVal *o, const char *key) {
    const JVal *m;
    if (!o || o->kind != J_OBJ) return 0;
    for (m = o->child; m; m = m->next) if (m->key && !strcmp(m->key, key)) return m;
    return 0;
}
static inline const char *jgets(const JVal *o, const char *key) { const JVal *v = jget(o, key); return v && v->kind == J_STR ? v->str : ""; }
static inline int jgeti(const JVal *o, const char *key, int dflt) {
    const JVal *v = jget(o, key);
    return v && v->kind == J_NUM && v->num == (int)v->num ? (int)v->num : dflt;
}

static inline char *slurp(const char *path, size_t *len) {
    FILE *f = fopen(path, "rb");
    char *buf = 0;
    long n;
    if (!f) return 0;
    if (fseek(f, 0, SEEK_END) == 0 && (n = ftell(f)) >= 0 && fseek(f, 0, SEEK_SET) == 0 && (buf = malloc((size_t)n + 1))) {
        if (fread(buf, 1, (size_t)n, f) != (size_t)n) { free(buf); buf = 0; }
        else { buf[n] = 0; *len = (size_t)n; }
    }
    fclose(f);
    return buf;
}

#endif
