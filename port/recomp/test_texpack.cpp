// P114: texture pack loader tests on generated fixture packs (no disc data, no pack pixels: the PNGs are a signature
// and an IHDR only). Built and run by tools/test_recomp_plugins.py.
#include "texpack.h"
#include "sha256.h"
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

using namespace cvs2::recomp;
namespace fs = std::filesystem;
static int failures = 0;
#define CHECK(c) do { if (!(c)) { std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #c); ++failures; } } while (0)

static void write(const fs::path &p, const std::string &s) {
    fs::create_directories(p.parent_path());
    std::ofstream(p, std::ios::binary) << s;
}
static std::string fake_png(int w, int h) {
    std::string d("\x89PNG\r\n\x1a\n", 8);
    d += std::string("\0\0\0\x0d", 4) + "IHDR";
    for (int v : {w, h})
        for (int sh = 24; sh >= 0; sh -= 8) d += static_cast<char>((v >> sh) & 0xFF);
    d += std::string("\x08\x06\0\0\0", 5) + std::string(4, '\0') + std::string("\0\0\0\0IEND", 8) + std::string(4, '\0');
    return d;
}
static std::string sha(const std::string &s) { return sha256_hex(reinterpret_cast<const uint8_t *>(s.data()), s.size()); }
static std::string plugin(const std::string &game = "SLUS-20246", const std::string &kind = "texture-pack", int scale = 4) {
    return "{\"format\": 1, \"game\": \"" + game + "\", \"id\": \"test-pack\", \"name\": \"Test pack\", \"version\": \"0.1\", "
           "\"min_engine\": 1, \"kind\": \"" + kind + "\", \"texture_pack\": {\"scale\": " + std::to_string(scale) +
           ", \"content\": \"recipe-built\"}}";
}
static bool refused(const fs::path &dir, const std::string &needle) {
    try { TexturePack::load(dir.string()); }
    catch (const std::exception &e) {
        if (std::string(e.what()).find(needle) != std::string::npos) return true;
        std::fprintf(stderr, "refusal without '%s': %s\n", needle.c_str(), e.what());
        return false;
    }
    std::fprintf(stderr, "not refused (expected '%s')\n", needle.c_str());
    return false;
}

int main(int argc, char **argv) {
    const fs::path root = argc > 1 ? fs::path(argv[1]) : fs::temp_directory_path() / "cvs2_test_texpack";
    fs::remove_all(root);
    const fs::path pack = root / "pack";
    const std::string a = fake_png(256, 256), b = fake_png(128, 64), c = fake_png(100, 100);
    write(pack / "tex/afs02_000_0.png", a);
    write(pack / "ss/349/chars/0000_64x64.png", fake_png(256, 256));
    write(pack / "tex/odd_size.png", c);
    write(pack / "tex/tampered.png", b);
    write(pack / "tex/notpng.png", "hello");
    write(pack / "plugin.json", plugin());
    write(pack / "manifest.json",
          "{\"schema\": 1, \"count\": 6, \"entries\": {"
          "\"tex/afs02_000_0\": {\"post_sha256\": \"" + sha(a) + "\", \"class\": \"other\"},"
          "\"ss/349/chars/0000_64x64\": {\"post_sha256\": \"" + sha(fake_png(256, 256)) + "\"},"
          "\"tex/odd_size\": {\"post_sha256\": \"" + sha(c) + "\"},"
          "\"tex/tampered\": {\"post_sha256\": \"" + sha(a) + "\"},"
          "\"tex/notpng\": {\"post_sha256\": \"" + sha("hello") + "\"},"
          "\"tex/gone\": {\"post_sha256\": \"" + sha(a) + "\"}}, \"untraced\": []}");

    auto p = TexturePack::load(pack.string());
    CHECK(p->id() == "test-pack" && p->scale() == 4 && p->size() == 6 && p->missing_files() == 1);
    TexHit h = p->lookup("tex/afs02_000_0", 64, 64);
    CHECK(h.result == TexLookup::Hd && h.w == 256 && h.h == 256 && h.path.find("afs02_000_0.png") != std::string::npos);
    CHECK(p->lookup("tex/afs02_000_0", 64, 64).result == TexLookup::Hd);            // cached
    CHECK(p->lookup("tex/afs02_000_0", 32, 32).result == TexLookup::WrongSize);     // not 4 x the original
    CHECK(p->lookup("ss/349/chars/0000_64x64", 64, 64).result == TexLookup::Hd);
    CHECK(p->lookup("tex/odd_size", 64, 64).result == TexLookup::WrongSize);
    CHECK(p->lookup("tex/tampered", 32, 16).result == TexLookup::BadHash);
    CHECK(p->lookup("tex/notpng", 1, 1).result == TexLookup::NotPng);
    CHECK(p->lookup("tex/gone", 64, 64).result == TexLookup::MissingFile);
    CHECK(p->lookup("tex/never_upscaled", 64, 64).result == TexLookup::NotInPack);
    CHECK(p->summary().find("6 keys, 1 files missing") != std::string::npos);

    // refusals: each is a whole-pack refusal with a message
    auto variant = [&](const std::string &name, const std::string &plug, const std::string &man) {
        const fs::path d = root / name;
        if (!plug.empty()) write(d / "plugin.json", plug);
        if (!man.empty()) write(d / "manifest.json", man);
        return d;
    };
    const std::string ok_man = "{\"schema\": 1, \"entries\": {}}";
    CHECK(refused(variant("no-plugin", "", ok_man), "no plugin.json"));
    CHECK(refused(variant("wrong-game", plugin("SLUS-99999"), ok_man), "SLUS-20246"));
    CHECK(refused(variant("wrong-kind", plugin("SLUS-20246", "gameplay"), ok_man), "not texture-pack"));
    CHECK(refused(variant("bad-scale", plugin("SLUS-20246", "texture-pack", 1), ok_man), "scale"));
    CHECK(refused(variant("no-manifest", plugin(), ""), "manifest.json"));
    CHECK(refused(variant("bad-json", plugin(), "{\"schema\": 1,"), "manifest.json"));
    CHECK(refused(variant("new-schema", plugin(), "{\"schema\": 2, \"entries\": {}}"), "newer"));
    CHECK(refused(variant("no-entries", plugin(), "{\"schema\": 1}"), "entries"));
    CHECK(refused(variant("bad-key", plugin(), "{\"schema\": 1, \"entries\": {\"../x\": {\"post_sha256\": \"" + sha(a) + "\"}}}"), "bad key"));
    CHECK(refused(variant("bad-sha", plugin(), "{\"schema\": 1, \"entries\": {\"tex/a\": {\"post_sha256\": \"xyz\"}}}"), "post_sha256"));

    // CVS2_TEXPACK: a refused pack gives no active pack; a good one is active
    setenv("CVS2_TEXPACK", (root / "wrong-game").string().c_str(), 1);
    init_texture_pack();
    CHECK(active_texture_pack() == nullptr);
    setenv("CVS2_TEXPACK", pack.string().c_str(), 1);
    init_texture_pack();
    CHECK(active_texture_pack() && active_texture_pack()->size() == 6);

    fs::remove_all(root);
    if (failures) { std::fprintf(stderr, "test_texpack: %d failures\n", failures); return 1; }
    std::printf("test_texpack: OK\n");
    return 0;
}
