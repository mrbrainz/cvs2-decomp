#pragma once
// P141: installed plugins (docs/plugins.md). A plugin is a folder <plugins dir>/<id>/ holding plugin.json; which
// plugins are on is plugins.json in the save directory, written by the launcher. The player only reads both.
#include <map>
#include <memory>
#include <string>
#include <vector>

namespace cvs2::recomp {
constexpr int kPluginFormat = 1;      // plugin.json / plugins.json "format" this engine reads
constexpr int kPluginEngineApi = 1;   // a manifest's "min_engine" must not exceed this

// Minimal JSON value (objects, arrays, strings, numbers, true/false/null) for the plugin files.
struct Json {
    enum Kind { Null, Bool, Number, String, Array, Object } kind = Null;
    bool b = false;
    double n = 0;
    std::string s;
    std::vector<Json> a;
    std::map<std::string, Json> o;
    const Json *get(const std::string &key) const;  // object member or nullptr
    std::string str(const std::string &key, const std::string &def = {}) const;
};
Json parse_json(const std::string &text);  // throws std::runtime_error with the position

struct PluginInfo {
    std::string id, name, kind, version, dir, error;  // error: why it is refused (empty = valid)
    bool enabled = false;
    Json manifest;
};
struct PluginSet {
    std::string root;                  // plugins directory searched
    std::vector<PluginInfo> plugins;   // every folder with a plugin.json, valid or not
    std::vector<std::string> log;      // one line per decision, for game.log
    // the active render plugin's settings ("" = none): render_scale 1-5|fit, texture filter spec for gs_gpu
    std::string render_scale, texture_filter, render_plugin;
    std::string texture_pack;          // P114: folder of the active texture pack ("" = none)
};

// Validates one manifest; returns the refusal reason or "".
std::string check_plugin_manifest(const Json &m, const std::string &folder_id);
// Reads <root>/*/plugin.json and <save_dir>/plugins.json. root "" = <save_dir>/plugins (CVS2_PLUGIN_DIR overrides).
PluginSet load_plugins(const std::string &save_dir, const std::string &root = {});
// Texture filter spec ("sprite=scale4x,poly=bilinear") from a manifest's render.texture_filter object; throws.
std::string texture_filter_spec(const Json &filters);
}
