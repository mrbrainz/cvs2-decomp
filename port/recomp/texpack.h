#pragma once
// P114: texture pack loader (docs/plugins.md "Texture packs"). A pack is a plugin folder (kind texture-pack) holding
// plugin.json, the HD pipeline's manifest.json (per key: post_sha256, ...) and <key>.png at N x the original size.
// The loader validates the pack and answers per P113 key: the HD image, or a fallback to the original with a reason.
// It draws nothing: substitution in the GS GPU backend is P144.
#include "plugins.h"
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

private:
    std::string m_id, m_dir, m_name, m_version, m_content;
    int m_scale = 0;
    size_t m_missingFiles = 0;
    std::map<std::string, std::string> m_sha;   // key -> post_sha256
    mutable std::mutex m_mutex;
    std::map<std::string, TexHit> m_checked;    // key -> answer (file hashed once)
    std::map<TexLookup, uint64_t> m_counts;
    std::map<TexLookup, int> m_logged;
};

// The pack chosen at start: CVS2_TEXPACK=<pack folder> (the player sets it from the enabled texture-pack plugin;
// a dev folder such as assets/hd/pack works directly). nullptr when unset or refused; refusals are logged.
TexturePack *active_texture_pack();
void init_texture_pack();   // call once at start, before any lookup
}
