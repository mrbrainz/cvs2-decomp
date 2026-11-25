// P97: disc image support (disc_image.h). The ISO 9660 lookups are port/shims/host_iso.c (port_iso.h).
#include "disc_image.h"
#include "override_abi.h"
extern "C" {
#include "port_iso.h"
}
#ifdef __APPLE__
#include <CommonCrypto/CommonDigest.h>
#else
#include <openssl/sha.h>
#endif
#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <stdexcept>

namespace cvs2::recomp {
namespace fs = std::filesystem;
const char expected_elf_sha256[] = "46ab088ecadb7b4542c397bdd63747931260dbc040f08fa2fca8593e3e1dad2d";
const char retail_image_sha256[] = "61d80f0729e40ac9d598fcd3d9adadd6edbbb385b7c11defb109e076b889a7b8";

namespace {
struct Sha256 {
#ifdef __APPLE__
    CC_SHA256_CTX ctx;
    Sha256() { CC_SHA256_Init(&ctx); }
    void update(const void *p, size_t n) { CC_SHA256_Update(&ctx, p, static_cast<CC_LONG>(n)); }
    std::string hex() { unsigned char h[32]; CC_SHA256_Final(h, &ctx); return to_hex(h); }
#else
    SHA256_CTX ctx;
    Sha256() { SHA256_Init(&ctx); }
    void update(const void *p, size_t n) { SHA256_Update(&ctx, p, n); }
    std::string hex() { unsigned char h[32]; SHA256_Final(h, &ctx); return to_hex(h); }
#endif
    static std::string to_hex(const unsigned char *h) {
        char out[65];
        for (int i = 0; i < 32; ++i) std::snprintf(out + i * 2, 3, "%02x", h[i]);
        return out;
    }
};

std::vector<uint8_t> read_range(const std::string &path, uint64_t offset, uint32_t size) {
    std::ifstream in(path, std::ios::binary);
    std::vector<uint8_t> data(size);
    if (!in.seekg(static_cast<std::streamoff>(offset)) || !in.read(reinterpret_cast<char *>(data.data()), size))
        throw std::runtime_error("Could not read " + path);
    return data;
}

std::string image_name(const std::string &image) { return fs::path(image).filename().string(); }

std::string image;  // install_disc_image

// sceCdSearchFile(sceCdlFILE *fp a0, const char *name a1) -> 1 found / 0. sceCdlFILE: u32 lsn, u32 size,
// char name[16], u8 date[8]; written as the runtime's own handler writes it (leaf name without ";1", date 0).
void cd_search_file(uint8_t *ram, R5900Context *c, PS2Runtime *) {
    const uint32_t file = word(*c, 4), name_addr = word(*c, 5);
    std::string name;
    for (uint32_t i = 0; i < 260; ++i) {
        const char ch = static_cast<char>(*span(ram, name_addr + i, 1));
        if (!ch) break;
        name += ch;
    }
    uint32_t lsn = 0, size = 0;
    if (name.empty() || port_iso_find(image.c_str(), name.c_str(), &lsn, &size)) {
        std::fprintf(stderr, "[disc] sceCdSearchFile: %s not in %s\n", name.c_str(), image_name(image).c_str());
        return result(*c, 0);
    }
    std::array<uint8_t, 32> packed{};
    std::memcpy(packed.data(), &lsn, 4);
    std::memcpy(packed.data() + 4, &size, 4);
    std::string leaf = name.substr(name.find_last_of("\\/") == std::string::npos ? 0 : name.find_last_of("\\/") + 1);
    if (auto semi = leaf.find(';'); semi != std::string::npos) leaf.resize(semi);
    std::strncpy(reinterpret_cast<char *>(packed.data() + 8), leaf.c_str(), 15);
    std::memcpy(span(ram, file, 32), packed.data(), 32);
    static int traced = 0;
    if (traced++ < 32) std::fprintf(stderr, "[disc] sceCdSearchFile %s lsn=0x%x size=0x%x\n", name.c_str(), lsn, size);
    result(*c, 1);
}
}

std::string sha256_hex(const uint8_t *data, size_t size) {
    Sha256 s;
    s.update(data, size);
    return s.hex();
}

std::string sha256_file(const std::string &path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) throw std::runtime_error("Cannot open " + path);
    std::vector<char> block(1 << 20);
    Sha256 s;
    while (in.read(block.data(), static_cast<std::streamsize>(block.size())) || in.gcount())
        s.update(block.data(), static_cast<size_t>(in.gcount()));
    if (in.bad()) throw std::runtime_error("Could not read " + path);
    return s.hex();
}

bool is_disc_image(const std::string &path) {
    std::error_code ec;
    if (!fs::is_regular_file(path, ec)) return false;
    std::ifstream in(path, std::ios::binary);
    char magic[4] = {};
    in.read(magic, 4);
    return std::memcmp(magic, "\177ELF", 4) != 0;
}

std::vector<uint8_t> read_game_elf(const std::string &path) {
    if (!is_disc_image(path)) {
        std::ifstream in(path, std::ios::binary);
        if (!in) throw std::runtime_error("Missing game ELF: " + path);
        return std::vector<uint8_t>((std::istreambuf_iterator<char>(in)), {});
    }
    uint32_t lsn = 0, size = 0;
    const int r = port_iso_find(path.c_str(), "SLUS_202.46", &lsn, &size);
    if (r == -2) throw std::runtime_error(path + " is not a disc image (ISO 9660) or cannot be read");
    if (r) throw std::runtime_error("Unknown disc image " + path +
                                    ": it has no SLUS_202.46. Only Capcom vs. SNK 2 (SLUS-20246, NTSC-U) is supported.");
    return read_range(path, static_cast<uint64_t>(lsn) * PORT_ISO_SECTOR, size);
}

std::string check_disc_image(const std::string &image_path) {
    const auto elf = read_game_elf(image_path);
    const auto elf_hash = sha256_hex(elf.data(), elf.size());
    if (elf_hash != expected_elf_sha256)
        throw std::runtime_error("Unknown disc image " + image_path + ": its SLUS_202.46 is not the retail "
                                 "SLUS-20246 executable (SHA-256 " + elf_hash + "). Patched or other-region "
                                 "discs are not supported.");
    for (const char *afs : {"PS2/AFS00.AFS", "PS2/AFS01.AFS", "PS2/AFS02.AFS", "PS2/AFS03.AFS"})
        if (port_iso_find(image_path.c_str(), afs, nullptr, nullptr))
            throw std::runtime_error("Disc image " + image_path + " has no " + afs + ": incomplete image");
    const auto whole = sha256_file(image_path);
    return whole == retail_image_sha256 ? "SLUS-20246 retail image (Redump)"
                                        : "unrecognised SLUS-20246 image (retail ELF, image SHA-256 " + whole +
                                              "; data may differ, behaviour UNVERIFIED)";
}

const std::string &disc_image_path() { return image; }

std::vector<uint8_t> read_disc_file(const std::string &image_path, const std::string &path) {
    uint32_t lsn = 0, size = 0;
    if (port_iso_find(image_path.c_str(), path.c_str(), &lsn, &size))
        throw std::runtime_error(path + " not found in " + image_path);
    return read_range(image_path, static_cast<uint64_t>(lsn) * PORT_ISO_SECTOR, size);
}

int install_disc_image(PS2Runtime &runtime, const std::string &image_path) {
    image = fs::absolute(image_path).string();
    setenv("PORT_DISC_IMAGE", image.c_str(), 1);
    return runtime.replaceFunction(0x0010C600, cd_search_file) ? 1 : 0;
}
}
