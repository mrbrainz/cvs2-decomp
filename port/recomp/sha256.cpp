// SHA-256 helpers (moved out of disc_image.cpp for P114 so the texture pack loader and its test need no disc code).
#include "sha256.h"
#ifdef __APPLE__
#include <CommonCrypto/CommonDigest.h>
#else
#include <openssl/sha.h>
#endif
#include <cstdio>
#include <fstream>
#include <stdexcept>
#include <vector>

namespace cvs2::recomp {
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
}
