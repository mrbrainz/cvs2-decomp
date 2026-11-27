#pragma once
// P114: texture pack loader (docs/plugins.md "Texture packs"). A pack is a plugin folder (kind texture-pack) holding
// plugin.json, the HD pipeline's manifest.json (per key: post_sha256, ...) and <key>.png at N x the original size.
// The loader validates the pack and answers per P113 key: the HD image, or a fallback to the original with a reason.
// It draws nothing: substitution in the GS GPU backend is P144.
#include "plugins.h"
#include "png_read.h"
#include <list>
#include <unordered_map>
#include <cstdint>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

namespace cvs2::recomp {
constexpr int kTexturePackSchema = 1;   // manifest.json "schema" this build reads

enum class TexLookup { Hd, NotInPack, MissingFile, BadHash, NotPng, WrongSize };
const char *tex_lookup_name(TexLookup r);

struct TexHit {
    TexLookup result = TexLookup::NotInPack;
    std::string path;   // the PNG (result Hd)
    int w = 0, h = 0;   // its size
};

class TexturePack {
public:
    // Loads <dir>/plugin.json and its manifest; throws std::runtime_error with the refusal message.
    static std::unique_ptr<TexturePack> load(const std::string &dir);
    // Per-key answer; orig_w/orig_h: the original image size (the PNG must be scale x that). The file is read and
    // hashed on the first lookup of a key and the answer cached. Thread-safe.
    TexHit lookup(const std::string &key, int orig_w, int orig_h);
    const std::string &id() const { return m_id; }
    const std::string &dir() const { return m_dir; }
    int scale() const { return m_scale; }
    size_t size() const { return m_sha.size(); }
    size_t missing_files() const { return m_missingFiles; }
    std::string summary() const;   // one line: id, entries, missing files, lookups by result

    // P144 source index (index.json, tools/hd_pack_index.py): a tile is a block of a key's original that the game
    // uploads as one GS texture region, found by the FNV-1a 64 hash of its palette indices.
    struct Tile { std::string key; int x = 0, y = 0, w = 0, h = 0; };
    static uint64_t tile_hash(const uint8_t *idx, size_t stride, int w, int h);
    const Tile *tile(uint64_t hash) const;
    bool has_index() const { return !m_tiles.empty(); }
    // sizes of tiles placed at a texture's origin (TIM2 pictures) and square block sizes (sprite char slots)
    const std::vector<std::pair<int, int>> &origin_sizes() const { return m_originSizes; }
    const std::vector<int> &block_sizes() const { return m_blockSizes; }
    // The decoded HD image of a key (checked as lookup() does, then decoded and kept in a cache of at most
    // CVS2_TEXPACK_CACHE_MB, default 768); nullptr when the key falls back.
    std::shared_ptr<const PngImage> image(const std::string &key);
    uint64_t decode_count() const { return m_decoded; }
    double decode_ms() const { return m_decodeMs; }
    size_t cache_bytes() const { return m_cacheBytes; }

private:
    std::string m_id, m_dir, m_name, m_version, m_content;
    int m_scale = 0;
    size_t m_missingFiles = 0;
    std::map<std::string, std::string> m_sha;   // key -> post_sha256
    mutable std::mutex m_mutex;
    std::map<std::string, TexHit> m_checked;    // key -> answer (file hashed once)
    std::map<TexLookup, uint64_t> m_counts;
    std::map<TexLookup, int> m_logged;
    std::map<std::string, std::pair<int, int>> m_orig;          // key -> original size (index.json)
    std::unordered_map<uint64_t, Tile> m_tiles;
    std::vector<std::pair<int, int>> m_originSizes;
    std::vector<int> m_blockSizes;
    size_t m_collisions = 0;
    std::list<std::pair<std::string, std::shared_ptr<const PngImage>>> m_lru;   // front = most recent
    std::unordered_map<std::string, decltype(m_lru)::iterator> m_images;
    size_t m_cacheBytes = 0, m_cacheMax = 768u << 20;
    uint64_t m_decoded = 0;
    double m_decodeMs = 0;
    void load_index(const std::string &file);
};

// The pack chosen at start: CVS2_TEXPACK=<pack folder> (the player sets it from the enabled texture-pack plugin;
// a dev folder such as assets/hd/pack works directly). nullptr when unset or refused; refusals are logged.
TexturePack *active_texture_pack();
void init_texture_pack();   // call once at start, before any lookup
}
