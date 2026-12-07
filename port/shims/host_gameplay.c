/* Gameplay plugins (P147): plugin.json reader for the native port, AFS entry overlay and data patches.
 * Format: docs/plugins.md (the checks the recomp's plugins.cpp made; the launcher repeats them); PRO: docs/pro-rules.md. */

#include "port_gameplay.h"
#include "port_rules.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const char *port_save_dir(void);

#define GP_FORMAT     1  /* plugin.json format this build reads */
#define GP_ENGINE     2  /* plugin engine API (min_engine); 2: rule modules (P188) */
#define GP_MAX_AFS    4
#define GP_MAX_ENABLE 32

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

static void jfree(JVal *v) {
    while (v) {
        JVal *n = v->next;
        jfree(v->child);
        free(v->str); free(v->key); free(v);
        v = n;
    }
}

static void jws(JIn *in) { while (in->p < in->end && (*in->p == ' ' || *in->p == '\t' || *in->p == '\n' || *in->p == '\r')) in->p++; }

static char *jstr(JIn *in) {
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

static JVal *jval(JIn *in, int depth) {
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

static JVal *jparse(const char *text, size_t len) {
    JIn in = { text, text + len, 0 };
    JVal *v = jval(&in, 0);
    jws(&in);
    if (v && (in.err || in.p != in.end)) { jfree(v); v = 0; }
    return v;
}

static const JVal *jget(const JVal *o, const char *key) {
    const JVal *m;
    if (!o || o->kind != J_OBJ) return 0;
    for (m = o->child; m; m = m->next) if (m->key && !strcmp(m->key, key)) return m;
    return 0;
}
static const char *jgets(const JVal *o, const char *key) { const JVal *v = jget(o, key); return v && v->kind == J_STR ? v->str : ""; }
static int jgeti(const JVal *o, const char *key, int dflt) {
    const JVal *v = jget(o, key);
    return v && v->kind == J_NUM && v->num == (int)v->num ? (int)v->num : dflt;
}

static char *slurp(const char *path, size_t *len) {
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

/* ---- active gameplay plugin ---- */
typedef struct { int archive; char dir[512]; int *fids; int nfids; } GpAfs;

static struct {
    char id[64];
    char rules[64];
    GpAfs afs[GP_MAX_AFS];
    int nafs;
    uint8_t *patch_blob;
    PortDataPatch *patches;
    int npatches;
} gp;

void port_gameplay_reset(void) {
    int i;
    for (i = 0; i < gp.nafs; i++) free(gp.afs[i].fids);
    free(gp.patch_blob); free(gp.patches);
    port_rules_reset();
    memset(&gp, 0, sizeof gp);
}

const char *port_gameplay_id(void) { return gp.id; }
const char *port_gameplay_rules(void) { return gp.rules; }
int port_gameplay_patch_count(void) { return gp.npatches; }
const PortDataPatch *port_gameplay_patch(int i) { return i >= 0 && i < gp.npatches ? &gp.patches[i] : 0; }

int port_gameplay_afs_path(int archive, int fid, char *out, size_t n) {
    int i, k;
    for (i = 0; i < gp.nafs; i++) {
        if (gp.afs[i].archive != archive) continue;
        for (k = 0; k < gp.afs[i].nfids; k++)
            if (gp.afs[i].fids[k] == fid) {
                snprintf(out, n, "%s/%d.bin", gp.afs[i].dir, fid);
                return 1;
            }
    }
    return 0;
}

int port_gameplay_apply_patches(void *mem, uint32_t base, uint32_t size) {
    int i;
    for (i = 0; i < gp.npatches; i++) {
        const PortDataPatch *p = &gp.patches[i];
        if (p->addr < base || p->addr - base > size || p->len > size - (p->addr - base)) return -1;
    }
    for (i = 0; i < gp.npatches; i++)
        memcpy((uint8_t *)mem + (gp.patches[i].addr - base), gp.patches[i].bytes, gp.patches[i].len);
    return gp.npatches;
}

static int valid_id(const char *s) {
    size_t n = strlen(s), i;
    if (!n || n >= sizeof gp.id) return 0;
    for (i = 0; i < n; i++)
        if (!((s[i] >= 'a' && s[i] <= 'z') || (s[i] >= '0' && s[i] <= '9') || s[i] == '-' || s[i] == '_' || s[i] == '.'))
            return 0;
    return 1;
}
static int plain_name(const char *s) { return *s && *s != '.' && !strchr(s, '/') && !strchr(s, '\\'); }

/* "CVS2DP\1\0", u32 count, {u32 addr, u32 len, bytes, pad to 4} (docs/plugins.md). */
static uint32_t rd32(const uint8_t *b) { return (uint32_t)b[0] | (uint32_t)b[1] << 8 | (uint32_t)b[2] << 16 | (uint32_t)b[3] << 24; }
static const char *load_patches(const char *path) {
    size_t len = 0, at = 12;
    uint8_t *b = (uint8_t *)slurp(path, &len);
    uint32_t n, i;
    if (!b) return "data_patches file missing";
    if (len < 12 || memcmp(b, "CVS2DP\1\0", 8)) { free(b); return "data_patches: bad header"; }
    n = rd32(b + 8);
    if (n > len / 8 || !(gp.patches = calloc(n ? n : 1, sizeof *gp.patches))) { free(b); return "data_patches: bad count"; }
    for (i = 0; i < n; i++) {
        uint32_t sz;
        if (len - at < 8) break;
        sz = rd32(b + at + 4);
        if (sz > len - at - 8) break;
        gp.patches[i].addr = rd32(b + at);
        gp.patches[i].len = sz;
        gp.patches[i].bytes = b + at + 8;
        at += 8 + sz + ((4 - sz % 4) % 4);
    }
    if (i != n || at != len) { free(b); free(gp.patches); gp.patches = 0; return "data_patches: truncated or trailing bytes"; }
    gp.patch_blob = b;
    gp.npatches = (int)n;
    return 0;
}

/* Returns 0 when applied, else the reason it was refused (gp is reset). */
static const char *apply_manifest(const JVal *m, const char *folder, const char *dir) {
    const JVal *g, *afs, *e;
    const char *rules, *patches;
    if (!m || m->kind != J_OBJ) return "plugin.json is not an object";
    if (jgeti(m, "format", 0) < 1) return "missing format";
    if (jgeti(m, "format", 0) > GP_FORMAT) return "format is newer than this game: update the game";
    if (strcmp(jgets(m, "game"), "SLUS-20246")) return "not a plugin for SLUS-20246";
    if (!valid_id(jgets(m, "id")) || strcmp(jgets(m, "id"), folder)) return "bad id or id does not match its folder";
    if (!*jgets(m, "name") || !*jgets(m, "version")) return "missing name or version";
    if (jgeti(m, "min_engine", 0) > GP_ENGINE) return "needs a newer engine: update the game";
    if (strcmp(jgets(m, "kind"), "gameplay")) return "not a gameplay plugin";
    if (!(g = jget(m, "gameplay")) || g->kind != J_OBJ) return "gameplay plugin without a gameplay object";
    rules = jgets(g, "rules");
    if (*rules) {
        size_t n = strlen(rules);
        char path[1024];
        const char *err;
        if (!plain_name(rules) || n < 6 || strcmp(rules + n - 5, ".wasm") || n >= sizeof gp.rules)
            return "gameplay.rules must name a .wasm rule module in the pack";
        snprintf(path, sizeof path, "%s/%s", dir, rules);
        if ((err = port_rules_load(path, folder)) != 0) return err;
        snprintf(gp.rules, sizeof gp.rules, "%s", rules);
    }
    if ((afs = jget(g, "afs")) != 0) {
        if (afs->kind != J_ARR) return "gameplay.afs must be a list";
        for (e = afs->child; e; e = e->next) {
            GpAfs *a;
            const JVal *ids, *x;
            int archive = jgeti(e, "archive", -1);
            if (gp.nafs == GP_MAX_AFS) return "too many gameplay.afs entries";
            if (archive < 0 || archive > 3 || !plain_name(jgets(e, "dir"))) return "gameplay.afs: archive 0-3 and a dir in the pack";
            if (!(ids = jget(e, "entries")) || ids->kind != J_ARR) return "gameplay.afs: entries must be a list";
            a = &gp.afs[gp.nafs++];
            a->archive = archive;
            snprintf(a->dir, sizeof a->dir, "%s/%s", dir, jgets(e, "dir"));
            for (x = ids->child; x; x = x->next) a->nfids++;
            if (!(a->fids = calloc(a->nfids ? (size_t)a->nfids : 1, sizeof *a->fids))) return "out of memory";
            a->nfids = 0;
            for (x = ids->child; x; x = x->next) {
                if (x->kind != J_NUM || x->num != (int)x->num || x->num < 0) return "gameplay.afs: entries must be ids";
                a->fids[a->nfids++] = (int)x->num;
            }
        }
    }
    patches = jgets(g, "data_patches");
    if (*patches) {
        char path[1024];
        const char *err;
        if (!plain_name(patches)) return "gameplay.data_patches must be a file name in the pack";
        snprintf(path, sizeof path, "%s/%s", dir, patches);
        if ((err = load_patches(path)) != 0) return err;
    }
    snprintf(gp.id, sizeof gp.id, "%s", folder);
    return 0;
}

static int cmp_str(const void *a, const void *b) { return strcmp(*(char *const *)a, *(char *const *)b); }

int port_gameplay_load(const char *save_dir, const char *plugin_root) {
    char path[1024], root[1024];
    const char *ids[GP_MAX_ENABLE];
    int nids = 0, i;
    size_t len = 0;
    char *text;
    JVal *list, *m;
    const JVal *en, *e;

    port_gameplay_reset();
    if (!save_dir) save_dir = port_save_dir();
    if (!plugin_root) plugin_root = getenv("CVS2_PLUGIN_DIR");
    if (plugin_root && *plugin_root) snprintf(root, sizeof root, "%s", plugin_root);
    else snprintf(root, sizeof root, "%s/plugins", save_dir);

    snprintf(path, sizeof path, "%s/plugins.json", save_dir);
    if (!(text = slurp(path, &len))) return 0;
    list = jparse(text, len);
    free(text);
    if (!list || jgeti(list, "format", 1) > GP_FORMAT) {
        fprintf(stderr, "plugins: %s ignored (unreadable or newer format): no plugins enabled\n", path);
        jfree(list);
        return 0;
    }
    if ((en = jget(list, "enabled")) != 0 && en->kind == J_ARR)
        for (e = en->child; e && nids < GP_MAX_ENABLE; e = e->next)
            if (e->kind == J_STR && valid_id(e->str)) ids[nids++] = e->str;
    qsort(ids, (size_t)nids, sizeof *ids, cmp_str);
    for (i = 0; i < nids; i++) {
        char dir[1024];
        const char *err;
        snprintf(dir, sizeof dir, "%s/%s", root, ids[i]);
        snprintf(path, sizeof path, "%s/plugin.json", dir);
        if (!(text = slurp(path, &len))) continue;
        m = jparse(text, len);
        free(text);
        if (!m) { fprintf(stderr, "plugins: %s refused: plugin.json is not valid JSON\n", ids[i]); continue; }
        if (!strcmp(jgets(m, "kind"), "render")) {   /* P199 */
            fprintf(stderr, "plugins: %s refused: render plugins are retired: set VIDEO in the game's Options\n", ids[i]);
            jfree(m);
            continue;
        }
        if (strcmp(jgets(m, "kind"), "gameplay")) { jfree(m); continue; }   /* texture packs: P198 */
        if (gp.id[0]) {
            fprintf(stderr, "plugins: %s not used: gameplay plugin %s is already active\n", ids[i], gp.id);
            jfree(m);
            continue;
        }
        if ((err = apply_manifest(m, ids[i], dir)) != 0) {
            fprintf(stderr, "plugins: %s refused: %s\n", ids[i], err);
            port_gameplay_reset();
        } else {
            int n = 0, k;
            for (k = 0; k < gp.nafs; k++) n += gp.afs[k].nfids;
            fprintf(stderr, "plugins: %s %s (gameplay): %d AFS entries, %d data patches, rules %s (%d hooks)\n", ids[i],
                    jgets(m, "version"), n, gp.npatches, gp.rules[0] ? gp.rules : "none", port_rules_hooks());
        }
        jfree(m);
    }
    jfree(list);
    return gp.id[0] != 0;
}
