// P141: plugin manifest / enabled-list tests on generated fixtures (no disc data). Built and run by
// tools/test_recomp_plugins.py: c++ -std=c++17 port/recomp/plugins.cpp port/recomp/test_plugins.cpp.
#include "plugins.h"
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <string>

using namespace cvs2::recomp;
namespace fs = std::filesystem;
static int failures = 0;
#define CHECK(c) do { if (!(c)) { std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #c); ++failures; } } while (0)

static void write(const fs::path &p, const std::string &s) {
    fs::create_directories(p.parent_path());
    std::ofstream(p) << s;
}
static std::string manifest(const std::string &id, const std::string &extra, const std::string &game = "SLUS-20246") {
    return "{\"format\": 1, \"game\": \"" + game + "\", \"id\": \"" + id + "\", \"name\": \"Test " + id +
           "\", \"version\": \"1.0.0\", \"min_engine\": 1, " + extra + "}";
}
static const PluginInfo *find(const PluginSet &s, const std::string &id) {
    for (const auto &p : s.plugins) if (p.id == id) return &p;
    return nullptr;
}

int main(int argc, char **argv) {
    const fs::path root = argc > 1 ? fs::path(argv[1]) : fs::temp_directory_path() / "cvs2_test_plugins";
    fs::remove_all(root);
    unsetenv("CVS2_PLUGIN_DIR");

    // JSON parser
    Json j = parse_json("{\"a\": [1, 2.5, -3e2], \"b\": \"x\\\"\\u00e9\", \"c\": true, \"d\": null, \"e\": {}}");
    CHECK(j.get("a")->a.size() == 3 && j.get("a")->a[2].n == -300);
    CHECK(j.str("b") == "x\"\xc3\xa9");
    CHECK(j.get("c")->b && j.get("d")->kind == Json::Null && j.get("e")->kind == Json::Object);
    bool threw = false;
    try { parse_json("{\"a\": 1,}"); } catch (const std::exception &) { threw = true; }
    CHECK(threw);
    threw = false;
    try { parse_json("{} x"); } catch (const std::exception &) { threw = true; }
    CHECK(threw);

    // no plugins directory, no plugins.json: nothing active (1x)
    PluginSet none = load_plugins(root.string());
    CHECK(none.plugins.empty() && none.render_scale.empty() && none.texture_filter.empty());

    const fs::path dir = root / "plugins";
    write(dir / "cvs2-4k" / "plugin.json", manifest("cvs2-4k",
          "\"kind\": \"render\", \"render\": {\"render_scale\": \"4\", \"texture_filter\": {\"sprite\": \"scale4x\", \"poly\": \"bilinear\"}}"));
    write(dir / "other-game" / "plugin.json", manifest("other-game", "\"kind\": \"render\", \"render\": {}", "SLUS-99999"));
    write(dir / "bad-json" / "plugin.json", "{\"format\": 1,");
    write(dir / "wrong-folder" / "plugin.json", manifest("not-this", "\"kind\": \"render\", \"render\": {}"));
    write(dir / "future" / "plugin.json", "{\"format\": 2, \"game\": \"SLUS-20246\"}");
    write(dir / "bad-filter" / "plugin.json", manifest("bad-filter",
          "\"kind\": \"render\", \"render\": {\"texture_filter\": {\"sprite\": \"xbr9\"}}"));
    write(dir / "hd-pack" / "plugin.json", manifest("hd-pack", "\"kind\": \"texture-pack\", \"texture_pack\": {\"scale\": 4}"));
    write(dir / "pack-noscale" / "plugin.json", manifest("pack-noscale", "\"kind\": \"texture-pack\", \"texture_pack\": {\"scale\": 1}"));
    write(dir / "pro" / "plugin.json", manifest("pro", "\"kind\": \"gameplay\""));
    write(dir / "second-4k" / "plugin.json", manifest("second-4k", "\"kind\": \"render\", \"render\": {\"render_scale\": \"2\"}"));

    // installed but none enabled: still 1x
    PluginSet off = load_plugins(root.string());
    CHECK(off.plugins.size() == 10);
    CHECK(find(off, "pack-noscale")->error.find("scale") != std::string::npos);
    CHECK(off.render_scale.empty());
    CHECK(find(off, "cvs2-4k") && find(off, "cvs2-4k")->error.empty());
    CHECK(find(off, "other-game")->error.find("SLUS-20246") != std::string::npos);
    CHECK(!find(off, "bad-json")->error.empty());
    CHECK(find(off, "wrong-folder")->error.find("folder") != std::string::npos);
    CHECK(find(off, "future")->error.find("newer") != std::string::npos);
    CHECK(!find(off, "bad-filter")->error.empty());
    CHECK(find(off, "hd-pack")->error.empty() && find(off, "pro")->error.empty());

    // enabled: the first valid render plugin (by id) applies; refused / other kinds are logged
    write(root / "plugins.json", "{\"format\": 1, \"enabled\": [\"second-4k\", \"cvs2-4k\", \"other-game\", \"hd-pack\", \"pro\", \"gone\"]}");
    PluginSet on = load_plugins(root.string());
    CHECK(on.render_plugin == "cvs2-4k");
    CHECK(on.render_scale == "4");
    CHECK(on.texture_filter == "poly=bilinear,sprite=scale4x");
    auto logged = [&](const std::string &s) {
        for (const auto &l : on.log) if (l.find(s) != std::string::npos) return true;
        return false;
    };
    CHECK(logged("other-game refused"));
    CHECK(logged("second-4k not used"));
    CHECK(logged("hd-pack 1.0.0 (texture-pack, x4)"));
    CHECK(on.texture_pack == (dir / "hd-pack").string());
    CHECK(logged("pro 1.0.0 (gameplay)"));
    CHECK(logged("gone is enabled but not installed"));

    // a refused render plugin alone gives 1x
    write(root / "plugins.json", "{\"format\": 1, \"enabled\": [\"other-game\"]}");
    CHECK(load_plugins(root.string()).render_scale.empty());
    // a broken enabled list enables nothing
    write(root / "plugins.json", "not json");
    PluginSet broken = load_plugins(root.string());
    CHECK(broken.render_scale.empty() && !broken.log.empty());
    // CVS2_PLUGIN_DIR points at a dev folder instead of <save>/plugins
    write(root / "plugins.json", "{\"format\": 1, \"enabled\": [\"dev-4k\"]}");
    write(root / "dev" / "dev-4k" / "plugin.json", manifest("dev-4k", "\"kind\": \"render\", \"render\": {\"render_scale\": \"fit\"}"));
    setenv("CVS2_PLUGIN_DIR", (root / "dev").string().c_str(), 1);
    PluginSet dev = load_plugins(root.string());
    CHECK(dev.render_scale == "fit" && dev.plugins.size() == 1);
    unsetenv("CVS2_PLUGIN_DIR");

    fs::remove_all(root);
    if (failures) { std::fprintf(stderr, "test_plugins: %d failures\n", failures); return 1; }
    std::printf("test_plugins: OK\n");
    return 0;
}
