// P141: plugin manifests and the enabled list (docs/plugins.md).
#include "plugins.h"
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <algorithm>

namespace cvs2::recomp {
namespace fs = std::filesystem;

const Json *Json::get(const std::string &key) const {
    if (kind != Object) return nullptr;
    auto it = o.find(key);
    return it == o.end() ? nullptr : &it->second;
}
std::string Json::str(const std::string &key, const std::string &def) const {
    const Json *v = get(key);
    return v && v->kind == String ? v->s : def;
}

namespace {
struct Parser {
    const std::string &t;
    size_t i = 0;
    [[noreturn]] void fail(const char *what) { throw std::runtime_error(std::string(what) + " at offset " + std::to_string(i)); }
    void ws() { while (i < t.size() && (t[i] == ' ' || t[i] == '\t' || t[i] == '\r' || t[i] == '\n')) ++i; }
    bool lit(const char *w) {
        size_t n = std::char_traits<char>::length(w);
        if (t.compare(i, n, w) != 0) return false;
        i += n;
        return true;
    }
    std::string string() {
        if (t[i] != '"') fail("expected string");
        std::string out;
        for (++i; i < t.size() && t[i] != '"'; ++i) {
            char c = t[i];
            if (static_cast<unsigned char>(c) < 0x20) fail("control character in string");
            if (c != '\\') { out += c; continue; }
            if (++i >= t.size()) fail("bad escape");
            switch (t[i]) {
            case '"': out += '"'; break; case '\\': out += '\\'; break; case '/': out += '/'; break;
            case 'b': out += '\b'; break; case 'f': out += '\f'; break; case 'n': out += '\n'; break;
            case 'r': out += '\r'; break; case 't': out += '\t'; break;
            case 'u': {
                if (i + 4 >= t.size()) fail("bad \\u escape");
                unsigned cp = static_cast<unsigned>(std::stoul(t.substr(i + 1, 4), nullptr, 16));
                i += 4;
                if (cp < 0x80) out += static_cast<char>(cp);
                else if (cp < 0x800) { out += static_cast<char>(0xC0 | cp >> 6); out += static_cast<char>(0x80 | (cp & 0x3F)); }
                else { out += static_cast<char>(0xE0 | cp >> 12); out += static_cast<char>(0x80 | (cp >> 6 & 0x3F)); out += static_cast<char>(0x80 | (cp & 0x3F)); }
                break;
            }
            default: fail("bad escape");
            }
        }
        if (i >= t.size()) fail("unterminated string");
        ++i;
        return out;
    }
    Json value(int depth) {
        if (depth > 32) fail("nesting too deep");
        ws();
        if (i >= t.size()) fail("unexpected end");
        Json v;
        char c = t[i];
        if (c == '{') {
            v.kind = Json::Object; ++i; ws();
            if (i < t.size() && t[i] == '}') { ++i; return v; }
            for (;;) {
                ws();
                std::string k = string();
                ws();
                if (i >= t.size() || t[i] != ':') fail("expected ':'");
                ++i;
                v.o[k] = value(depth + 1);
                ws();
                if (i < t.size() && t[i] == ',') { ++i; continue; }
                if (i < t.size() && t[i] == '}') { ++i; return v; }
                fail("expected ',' or '}'");
            }
        }
        if (c == '[') {
            v.kind = Json::Array; ++i; ws();
            if (i < t.size() && t[i] == ']') { ++i; return v; }
            for (;;) {
                v.a.push_back(value(depth + 1));
                ws();
                if (i < t.size() && t[i] == ',') { ++i; continue; }
                if (i < t.size() && t[i] == ']') { ++i; return v; }
                fail("expected ',' or ']'");
            }
        }
        if (c == '"') { v.kind = Json::String; v.s = string(); return v; }
        if (lit("true")) { v.kind = Json::Bool; v.b = true; return v; }
        if (lit("false")) { v.kind = Json::Bool; return v; }
        if (lit("null")) return v;
        if (c == '-' || (c >= '0' && c <= '9')) {
            size_t end = i + 1;
            while (end < t.size() && std::string("0123456789.eE+-").find(t[end]) != std::string::npos) ++end;
            v.kind = Json::Number;
            v.n = std::strtod(t.substr(i, end - i).c_str(), nullptr);
            i = end;
            return v;
        }
        fail("unexpected character");
    }
};

std::string read_file(const fs::path &p) {
    std::ifstream in(p, std::ios::binary);
    if (!in) throw std::runtime_error("cannot read " + p.string());
    std::ostringstream ss;
    ss << in.rdbuf();
    return ss.str();
}
int int_field(const Json &m, const char *key) {
    const Json *v = m.get(key);
    return v && v->kind == Json::Number ? static_cast<int>(v->n) : -1;
}
bool valid_id(const std::string &id) {
    if (id.empty() || id.size() > 64) return false;
    return std::all_of(id.begin(), id.end(), [](char c) {
        return (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '-' || c == '_' || c == '.';
    });
}
const char *const kModes[] = {"native", "nearest", "bilinear", "scale2x", "scale4x"};
}

Json parse_json(const std::string &text) {
    Parser p{text};
    Json v = p.value(0);
    p.ws();
    if (p.i != text.size()) p.fail("trailing data");
    return v;
}

std::string texture_filter_spec(const Json &filters) {
    if (filters.kind != Json::Object) throw std::runtime_error("render.texture_filter must be an object");
    std::string spec;
    for (const auto &[cls, mode] : filters.o) {
        if (cls != "sprite" && cls != "poly") throw std::runtime_error("unknown texture class '" + cls + "' (sprite, poly)");
        if (mode.kind != Json::String || std::find(std::begin(kModes), std::end(kModes), mode.s) == std::end(kModes))
            throw std::runtime_error("texture_filter." + cls + " must be native, nearest, bilinear, scale2x or scale4x");
        spec += (spec.empty() ? "" : ",") + cls + "=" + mode.s;
    }
    return spec;
}

std::string check_plugin_manifest(const Json &m, const std::string &folder_id) {
    if (m.kind != Json::Object) return "plugin.json is not an object";
    const int format = int_field(m, "format");
    if (format < 1) return "missing format";
    if (format > kPluginFormat) return "format " + std::to_string(format) + " is newer than this game (" +
                                       std::to_string(kPluginFormat) + "): update the game";
    if (m.str("game") != "SLUS-20246") return "not a plugin for SLUS-20246 (game \"" + m.str("game") + "\")";
    const std::string id = m.str("id");
    if (!valid_id(id)) return "bad id \"" + id + "\" (lower-case letters, digits, - _ .)";
    if (id != folder_id) return "id \"" + id + "\" does not match its folder \"" + folder_id + "\"";
    if (m.str("name").empty() || m.str("version").empty()) return "missing name or version";
    const int min_engine = int_field(m, "min_engine");
    if (min_engine > kPluginEngineApi) return "needs engine " + std::to_string(min_engine) + " (this game has " +
                                              std::to_string(kPluginEngineApi) + "): update the game";
    const std::string kind = m.str("kind");
    if (kind == "render") {
        const Json *r = m.get("render");
        if (!r || r->kind != Json::Object) return "render plugin without a render object";
        const std::string scale = r->str("render_scale", "fit");
        if (scale != "fit" && (scale.size() != 1 || scale[0] < '1' || scale[0] > '5'))
            return "render.render_scale must be 1-5 or fit";
        if (const Json *f = r->get("texture_filter")) {
            try { texture_filter_spec(*f); } catch (const std::exception &e) { return e.what(); }
        }
    } else if (kind == "texture-pack") {   // P114
        const Json *t = m.get("texture_pack");
        if (!t || t->kind != Json::Object) return "texture pack without a texture_pack object";
        const Json *scale = t->get("scale");
        if (!scale || scale->kind != Json::Number || scale->n != static_cast<int>(scale->n) || scale->n < 2 || scale->n > 8)
            return "texture_pack.scale must be a whole number 2-8";
        const std::string content = t->str("content", "art");
        if (content != "art" && content != "recipe-built") return "texture_pack.content must be art or recipe-built";
        const std::string man = t->str("manifest", "manifest.json");
        if (man.empty() || man.find('/') != std::string::npos || man.find('\\') != std::string::npos || man[0] == '.')
            return "texture_pack.manifest must be a file name in the pack folder";
    } else if (kind != "gameplay")
        return "unknown kind \"" + kind + "\" (render, texture-pack, gameplay)";
    return {};
}

PluginSet load_plugins(const std::string &save_dir, const std::string &root_in) {
    PluginSet set;
    set.root = root_in;
    if (set.root.empty()) {
        const char *env = std::getenv("CVS2_PLUGIN_DIR");
        set.root = env && *env ? env : (fs::path(save_dir) / "plugins").string();
    }
    // enabled list: {"format": 1, "enabled": ["id", ...]}
    std::vector<std::string> enabled;
    const fs::path list = fs::path(save_dir) / "plugins.json";
    if (fs::exists(list)) {
        try {
            Json j = parse_json(read_file(list));
            if (int_field(j, "format") > kPluginFormat) throw std::runtime_error("format is newer than this game");
            if (const Json *e = j.get("enabled"); e && e->kind == Json::Array)
                for (const Json &v : e->a)
                    if (v.kind == Json::String) enabled.push_back(v.s);
        } catch (const std::exception &e) {
            set.log.push_back("plugins.json ignored (" + std::string(e.what()) + "): no plugins enabled");
            enabled.clear();
        }
    }
    std::error_code ec;
    if (fs::is_directory(set.root, ec))
        for (const auto &entry : fs::directory_iterator(set.root, ec)) {
            if (!entry.is_directory() || !fs::exists(entry.path() / "plugin.json")) continue;
            PluginInfo p;
            p.dir = entry.path().string();
            p.id = entry.path().filename().string();
            try {
                p.manifest = parse_json(read_file(entry.path() / "plugin.json"));
                p.error = check_plugin_manifest(p.manifest, p.id);
            } catch (const std::exception &e) {
                p.error = std::string("plugin.json: ") + e.what();
            }
            p.name = p.manifest.str("name", p.id);
            p.kind = p.manifest.str("kind");
            p.version = p.manifest.str("version");
            p.enabled = std::find(enabled.begin(), enabled.end(), p.id) != enabled.end();
            set.plugins.push_back(std::move(p));
        }
    std::sort(set.plugins.begin(), set.plugins.end(), [](const PluginInfo &a, const PluginInfo &b) { return a.id < b.id; });
    for (const std::string &id : enabled)
        if (std::none_of(set.plugins.begin(), set.plugins.end(), [&](const PluginInfo &p) { return p.id == id; }))
            set.log.push_back("plugin " + id + " is enabled but not installed in " + set.root);
    for (PluginInfo &p : set.plugins) {
        if (!p.enabled) continue;
        if (!p.error.empty()) { set.log.push_back("plugin " + p.id + " refused: " + p.error); continue; }
        if (p.kind == "render") {
            if (!set.render_plugin.empty()) {
                set.log.push_back("plugin " + p.id + " not used: render plugin " + set.render_plugin + " is already active");
                continue;
            }
            const Json &r = *p.manifest.get("render");
            set.render_plugin = p.id;
            set.render_scale = r.str("render_scale", "fit");
            if (const Json *f = r.get("texture_filter")) set.texture_filter = texture_filter_spec(*f);
            set.log.push_back("plugin " + p.id + " " + p.version + " (render): render_scale " + set.render_scale +
                              (set.texture_filter.empty() ? "" : ", texture filter " + set.texture_filter));
        } else if (p.kind == "texture-pack") {
            if (!set.texture_pack.empty()) {
                set.log.push_back("plugin " + p.id + " not used: texture pack " + fs::path(set.texture_pack).filename().string() +
                                  " is already active");
                continue;
            }
            set.texture_pack = p.dir;
            set.log.push_back("plugin " + p.id + " " + p.version + " (texture-pack, x" +
                              std::to_string(static_cast<int>(p.manifest.get("texture_pack")->get("scale")->n)) +
                              "): loaded at start (texpack)");
        } else
            // P147: gameplay plugins run in the native source port only (user, 2026-12-03)
            set.log.push_back("plugin " + p.id + " " + p.version + " (" + p.kind + "): installed, " + p.kind +
                              " plugins run in the native port only");
    }
    return set;
}
}
