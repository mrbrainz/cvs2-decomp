// P114: texture pack loader (texpack.h, docs/plugins.md).
#include "texpack.h"
#include "sha256.h"
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <memory>
#include <sstream>
#include <stdexcept>

namespace cvs2::recomp {
namespace fs = std::filesystem;

const char *tex_lookup_name(TexLookup r) {
    switch (r) {
    case TexLookup::Hd: return "hd";
    case TexLookup::NotInPack: return "not in pack";
    case TexLookup::MissingFile: return "file missing";
    case TexLookup::BadHash: return "sha256 differs from the manifest";
    case TexLookup::NotPng: return "not a PNG";
    case TexLookup::WrongSize: return "wrong size";
    }
    return "?";
}

namespace {
std::string read_text(const fs::path &p) {
    std::ifstream in(p, std::ios::binary);
    if (!in) throw std::runtime_error("cannot read " + p.string());
    std::ostringstream ss;
    ss << in.rdbuf();
    return ss.str();
}
// keys are relative paths made of [A-Za-z0-9_.-/], no "..", no leading "/" (P113 keys: tex/..., ss/N/chars/...)
bool safe_key(const std::string &k) {
    if (k.empty() || k.size() > 200 || k[0] == '/' || k.find("..") != std::string::npos) return false;
    for (char c : k)
        if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_' || c == '-' ||
              c == '.' || c == '/'))
            return false;
    return true;
}
bool hex64(const std::string &s) {
    if (s.size() != 64) return false;
    for (char c : s)
        if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f'))) return false;
    return true;
}
// PNG signature + IHDR: width and height (big-endian) at bytes 16..23
bool png_size(const std::vector<uint8_t> &d, int &w, int &h) {
    static const uint8_t sig[8] = {0x89, 'P', 'N', 'G', '\r', '\n', 0x1A, '\n'};
    if (d.size() < 24 || !std::equal(sig, sig + 8, d.begin()) || std::string(d.begin() + 12, d.begin() + 16) != "IHDR")
        return false;
    auto be = [&](size_t o) { return static_cast<uint32_t>(d[o]) << 24 | d[o + 1] << 16 | d[o + 2] << 8 | d[o + 3]; };
    w = static_cast<int>(be(16));
    h = static_cast<int>(be(20));
    return w > 0 && h > 0;
}
}

std::unique_ptr<TexturePack> TexturePack::load(const std::string &dir) {
    std::unique_ptr<TexturePack> pp(new TexturePack());
    TexturePack &p = *pp;
    p.m_dir = dir;
    const fs::path root(dir);
    if (!fs::exists(root / "plugin.json"))
        throw std::runtime_error("texture pack " + dir + ": no plugin.json (pack-level fields: format, game, kind, scale)");
    Json m;
    try { m = parse_json(read_text(root / "plugin.json")); }
    catch (const std::exception &e) { throw std::runtime_error("texture pack " + dir + ": plugin.json: " + e.what()); }
    // the folder name need not match the id for a dev folder (CVS2_TEXPACK=assets/hd/pack); installed plugins are
    // matched by plugins.cpp
    const std::string why = check_plugin_manifest(m, m.str("id"));
    if (!why.empty()) throw std::runtime_error("texture pack " + dir + " refused: " + why);
    if (m.str("kind") != "texture-pack")
        throw std::runtime_error("texture pack " + dir + " refused: kind is \"" + m.str("kind") + "\", not texture-pack");
    const Json &t = *m.get("texture_pack");
    p.m_id = m.str("id");
    p.m_name = m.str("name");
    p.m_version = m.str("version");
    p.m_scale = static_cast<int>(t.get("scale")->n);
    p.m_content = t.str("content");
    const std::string manifest = t.str("manifest", "manifest.json");
    Json man;
    try { man = parse_json(read_text(root / manifest)); }
    catch (const std::exception &e) { throw std::runtime_error("texture pack " + p.m_id + ": " + manifest + ": " + e.what()); }
    const Json *schema = man.get("schema");
    if (!schema || schema->kind != Json::Number || schema->n < 1)
        throw std::runtime_error("texture pack " + p.m_id + ": " + manifest + " has no schema");
    if (schema->n > kTexturePackSchema)
        throw std::runtime_error("texture pack " + p.m_id + ": " + manifest + " schema " + std::to_string(int(schema->n)) +
                                 " is newer than this game reads (" + std::to_string(kTexturePackSchema) + "): update the game");
    const Json *entries = man.get("entries");
    if (!entries || entries->kind != Json::Object)
        throw std::runtime_error("texture pack " + p.m_id + ": " + manifest + " has no entries object");
    for (const auto &[key, e] : entries->o) {
        if (!safe_key(key))
            throw std::runtime_error("texture pack " + p.m_id + ": bad key \"" + key + "\" in " + manifest);
        const std::string sha = e.str("post_sha256");
        if (!hex64(sha))
            throw std::runtime_error("texture pack " + p.m_id + ": key " + key + " has no valid post_sha256");
        p.m_sha[key] = sha;
        if (!fs::exists(root / (key + ".png"))) ++p.m_missingFiles;
    }
    if (const char *mb = std::getenv("CVS2_TEXPACK_CACHE_MB")) p.m_cacheMax = static_cast<size_t>(std::max(64, std::atoi(mb))) << 20;
    p.load_index((root / t.str("index", "index.json")).string());
    return pp;
}

void TexturePack::load_index(const std::string &file) {
    if (!fs::exists(file)) {
        std::fprintf(stderr, "[texpack] %s: no %s (tools/hd_pack_index.py): images cannot be found in GS memory\n",
                     m_id.c_str(), fs::path(file).filename().string().c_str());
        return;
    }
    Json j;
    try { j = parse_json(read_text(file)); }
    catch (const std::exception &e) { std::fprintf(stderr, "[texpack] %s: %s ignored: %s\n", m_id.c_str(), file.c_str(), e.what()); return; }
    const Json *schema = j.get("schema"), *entries = j.get("entries");
    if (!schema || schema->n != 1 || j.str("hash") != "fnv1a64" || !entries || entries->kind != Json::Object) {
        std::fprintf(stderr, "[texpack] %s: %s has an unknown schema or hash: ignored\n", m_id.c_str(), file.c_str());
        return;
    }
    size_t noIndex = 0;
    for (const auto &[key, sha] : m_sha) {
        const Json *e = entries->get(key);
        if (!e) { ++noIndex; continue; }
        const int w = static_cast<int>(e->get("w") ? e->get("w")->n : 0), h = static_cast<int>(e->get("h") ? e->get("h")->n : 0);
        m_orig[key] = {w, h};
        const bool sprite = key.rfind("ss/", 0) == 0;
        if (const Json *tiles = e->get("tiles"); tiles && tiles->kind == Json::Array)
            for (const Json &t : tiles->a) {
                if (t.kind != Json::Array || t.a.size() != 5 || t.a[4].kind != Json::String) continue;
                Tile tl{key, int(t.a[0].n), int(t.a[1].n), int(t.a[2].n), int(t.a[3].n)};
                const uint64_t hash = std::strtoull(t.a[4].s.c_str(), nullptr, 16);
                if (!m_tiles.emplace(hash, tl).second) { ++m_collisions; continue; }
                if (sprite && tl.w == tl.h) {
                    if (std::find(m_blockSizes.begin(), m_blockSizes.end(), tl.w) == m_blockSizes.end()) m_blockSizes.push_back(tl.w);
                } else if (tl.x == 0 && tl.y == 0) {
                    if (std::find(m_originSizes.begin(), m_originSizes.end(), std::make_pair(tl.w, tl.h)) == m_originSizes.end())
                        m_originSizes.emplace_back(tl.w, tl.h);
                }
            }
    }
    std::sort(m_blockSizes.begin(), m_blockSizes.end());
    std::fprintf(stderr, "[texpack] %s: index %zu tiles (%zu duplicate sources), %zu origin sizes, block sizes",
                 m_id.c_str(), m_tiles.size(), m_collisions, m_originSizes.size());
    for (int s : m_blockSizes) std::fprintf(stderr, " %d", s);
    std::fprintf(stderr, "; %zu pack keys not indexed\n", noIndex);
}

uint64_t TexturePack::tile_hash(const uint8_t *idx, size_t stride, int w, int h) {
    uint64_t v = 0xCBF29CE484222325ull;
    auto mix = [&](uint8_t b) { v = (v ^ b) * 0x100000001B3ull; };
    mix(static_cast<uint8_t>(w & 255)); mix(static_cast<uint8_t>(w >> 8)); mix(static_cast<uint8_t>(h & 255)); mix(static_cast<uint8_t>(h >> 8));
    for (int y = 0; y < h; ++y) {
        const uint8_t *r = idx + y * stride;
        for (int x = 0; x < w; ++x) v = (v ^ r[x]) * 0x100000001B3ull;
    }
    return v;
}

const TexturePack::Tile *TexturePack::tile(uint64_t hash) const {
    auto it = m_tiles.find(hash);
    return it == m_tiles.end() ? nullptr : &it->second;
}

std::shared_ptr<const PngImage> TexturePack::image(const std::string &key) {
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        auto it = m_images.find(key);
        if (it != m_images.end()) {
            m_lru.splice(m_lru.begin(), m_lru, it->second);
            return it->second->second;
        }
    }
    auto o = m_orig.find(key);
    if (o == m_orig.end()) return nullptr;
    const TexHit hit = lookup(key, o->second.first, o->second.second);
    if (hit.result != TexLookup::Hd) return nullptr;
    const auto t0 = std::chrono::steady_clock::now();
    std::shared_ptr<PngImage> img;
    try {
        std::ifstream in(hit.path, std::ios::binary);
        std::vector<uint8_t> d((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
        img = std::make_shared<PngImage>(read_png(d.data(), d.size()));
    } catch (const std::exception &e) {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (m_logged[TexLookup::NotPng]++ < 5) std::fprintf(stderr, "[texpack] %s: %s: original used\n", key.c_str(), e.what());
        return nullptr;
    }
    std::lock_guard<std::mutex> lock(m_mutex);
    ++m_decoded;
    m_decodeMs += std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
    const size_t bytes = img->idx.size() + img->rgba.size() * 4;
    m_lru.emplace_front(key, img);
    m_images[key] = m_lru.begin();
    m_cacheBytes += bytes;
    while (m_cacheBytes > m_cacheMax && m_lru.size() > 1) {
        const auto &back = m_lru.back();
        m_cacheBytes -= back.second->idx.size() + back.second->rgba.size() * 4;
        m_images.erase(back.first);
        m_lru.pop_back();
    }
    return img;
}

TexHit TexturePack::lookup(const std::string &key, int orig_w, int orig_h) {
    std::lock_guard<std::mutex> lock(m_mutex);
    TexHit hit;
    auto cached = m_checked.find(key);
    if (cached != m_checked.end()) hit = cached->second;
    else {
        auto it = m_sha.find(key);
        if (it == m_sha.end()) hit.result = TexLookup::NotInPack;
        else {
            const fs::path png = fs::path(m_dir) / (key + ".png");
            std::ifstream in(png, std::ios::binary);
            if (!in) hit.result = TexLookup::MissingFile;
            else {
                std::vector<uint8_t> d((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
                if (sha256_hex(d.data(), d.size()) != it->second) hit.result = TexLookup::BadHash;
                else if (!png_size(d, hit.w, hit.h)) hit.result = TexLookup::NotPng;
                else { hit.result = TexLookup::Hd; hit.path = png.string(); }
            }
        }
        if (hit.result != TexLookup::NotInPack) m_checked[key] = hit;   // keys not in the pack cost one map lookup
    }
    // the size check is per lookup: the same key is always asked with its original size
    if (hit.result == TexLookup::Hd && (hit.w != orig_w * m_scale || hit.h != orig_h * m_scale)) {
        hit.result = TexLookup::WrongSize;
        hit.path.clear();
    }
    ++m_counts[hit.result];
    if (hit.result != TexLookup::Hd && hit.result != TexLookup::NotInPack && m_logged[hit.result]++ < 5)
        std::fprintf(stderr, "[texpack] %s: %s (%dx%d, original %dx%d x%d): original used\n", key.c_str(),
                     tex_lookup_name(hit.result), hit.w, hit.h, orig_w, orig_h, m_scale);
    return hit;
}

std::string TexturePack::summary() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    std::string s = m_id + " " + m_version + " (" + (m_content.empty() ? "art" : m_content) + ", x" +
                    std::to_string(m_scale) + "): " + std::to_string(m_sha.size()) + " keys, " +
                    std::to_string(m_missingFiles) + " files missing";
    if (!m_counts.empty()) {
        s += "; lookups";
        for (const auto &[r, n] : m_counts) s += std::string(" ") + tex_lookup_name(r) + " " + std::to_string(n);
    }
    return s;
}

namespace {
std::unique_ptr<TexturePack> s_pack;
}
TexturePack *active_texture_pack() { return s_pack.get(); }
void init_texture_pack() {
    const char *dir = std::getenv("CVS2_TEXPACK");
    if (!dir || !*dir) return;
    try {
        s_pack = TexturePack::load(dir);
        std::fprintf(stderr, "[texpack] %s from %s\n", s_pack->summary().c_str(), dir);
    } catch (const std::exception &e) {
        std::fprintf(stderr, "[texpack] %s; no texture pack\n", e.what());
    }
}
}
