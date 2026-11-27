// P114: texture pack loader tests on generated fixture packs (no disc data, no pack pixels: the PNGs are a signature
// and an IHDR only). Built and run by tools/test_recomp_plugins.py.
#include "texpack.h"
#include "sha256.h"
#include "png_read.h"
#include <zlib.h>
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

    // P144: tile hash agrees with tools/hd_pack_index.py fnv(3, 2, bytes([0, 1, 2, 3, 4, 5])) (rows of a wider image)
    {
        const uint8_t img[] = {0, 1, 2, 9, 3, 4, 5, 9};
        CHECK(TexturePack::tile_hash(img, 4, 3, 2) == 0xf73221d75088eeafull);
    }
    // P144: PNG reader: an indexed 4-bit image and an RGBA image, rows with filters none/sub/up/average/paeth
    {
        auto png = [](int w, int h, int depth, int ctype, const std::vector<uint8_t> &rows, bool plte) {
            auto chunk = [](const char *t, const std::string &d) {
                std::string c;
                for (int sh = 24; sh >= 0; sh -= 8) c += static_cast<char>((d.size() >> sh) & 0xFF);
                std::string td = std::string(t, 4) + d;
                const uLong crc = crc32(0, reinterpret_cast<const Bytef *>(td.data()), static_cast<uInt>(td.size()));
                c += td;
                for (int sh = 24; sh >= 0; sh -= 8) c += static_cast<char>((crc >> sh) & 0xFF);
                return c;
            };
            std::string ihdr;
            for (int v : {w, h}) for (int sh = 24; sh >= 0; sh -= 8) ihdr += static_cast<char>((v >> sh) & 0xFF);
            ihdr += static_cast<char>(depth); ihdr += static_cast<char>(ctype); ihdr += std::string(3, '\0');
            uLongf zn = compressBound(static_cast<uLong>(rows.size()));
            std::string z(zn, '\0');
            compress(reinterpret_cast<Bytef *>(&z[0]), &zn, rows.data(), static_cast<uLong>(rows.size()));
            z.resize(zn);
            std::string out("\x89PNG\r\n\x1a\n", 8);
            out += chunk("IHDR", ihdr);
            if (plte) out += chunk("PLTE", std::string(48, '\x10'));
            return out + chunk("IDAT", z) + chunk("IEND", "");
        };
        // 4 x 2 indexed, depth 4: indices 1 2 3 4 / 5 6 7 8, row 0 filter none, row 1 filter up (adds row 0's bytes)
        std::vector<uint8_t> rows = {0, 0x12, 0x34, 2, 0x56 - 0x12, 0x78 - 0x34};
        std::string p4 = png(4, 2, 4, 3, rows, true);
        PngImage a = read_png(reinterpret_cast<const uint8_t *>(p4.data()), p4.size());
        CHECK(a.indexed && a.w == 4 && a.h == 2 && a.idx == std::vector<uint8_t>({1, 2, 3, 4, 5, 6, 7, 8}));
        // 2 x 3 RGBA: row 0 sub, row 1 average, row 2 paeth; expected pixels p
        const uint8_t p[3][8] = {{10, 20, 30, 255, 40, 50, 60, 128}, {11, 21, 31, 254, 41, 51, 61, 127}, {12, 22, 32, 253, 42, 52, 62, 126}};
        std::vector<uint8_t> r;
        r.push_back(1);
        for (int x = 0; x < 8; ++x) r.push_back(static_cast<uint8_t>(p[0][x] - (x >= 4 ? p[0][x - 4] : 0)));
        r.push_back(3);
        for (int x = 0; x < 8; ++x) r.push_back(static_cast<uint8_t>(p[1][x] - ((x >= 4 ? p[1][x - 4] : 0) + p[0][x]) / 2));
        r.push_back(4);
        for (int x = 0; x < 8; ++x) {
            const int A = x >= 4 ? p[2][x - 4] : 0, B = p[1][x], C = x >= 4 ? p[1][x - 4] : 0, pp = A + B - C;
            const int pa = std::abs(pp - A), pb = std::abs(pp - B), pc = std::abs(pp - C);
            r.push_back(static_cast<uint8_t>(p[2][x] - (pa <= pb && pa <= pc ? A : pb <= pc ? B : C)));
        }
        std::string p6 = png(2, 3, 8, 6, r, false);
        PngImage b = read_png(reinterpret_cast<const uint8_t *>(p6.data()), p6.size());
        CHECK(!b.indexed && b.w == 2 && b.h == 3);
        CHECK(b.rgba.size() == 6 && b.rgba[0] == (10u | 20u << 8 | 30u << 16 | 255u << 24) && b.rgba[5] == (42u | 52u << 8 | 62u << 16 | 126u << 24));
        bool threw = false;
        try { read_png(reinterpret_cast<const uint8_t *>("not a png at all"), 16); } catch (const std::exception &) { threw = true; }
        CHECK(threw);
    }

    fs::remove_all(root);
    if (failures) { std::fprintf(stderr, "test_texpack: %d failures\n", failures); return 1; }
    std::printf("test_texpack: OK\n");
    return 0;
}
