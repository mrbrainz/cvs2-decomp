// P144: minimal PNG reader (png_read.h).
#include "png_read.h"
#include <cstdlib>
#include <cstring>
#include <stdexcept>
#include <zlib.h>

namespace cvs2::recomp {
namespace {
uint32_t be32(const uint8_t *p) { return uint32_t(p[0]) << 24 | uint32_t(p[1]) << 16 | uint32_t(p[2]) << 8 | p[3]; }
int paeth(int a, int b, int c) {
    const int p = a + b - c, pa = std::abs(p - a), pb = std::abs(p - b), pc = std::abs(p - c);
    return pa <= pb && pa <= pc ? a : pb <= pc ? b : c;
}
}

PngImage read_png(const uint8_t *d, size_t n) {
    static const uint8_t sig[8] = {0x89, 'P', 'N', 'G', '\r', '\n', 0x1A, '\n'};
    if (n < 8 || std::memcmp(d, sig, 8) != 0) throw std::runtime_error("not a PNG");
    PngImage img;
    int depth = 0, ctype = -1;
    std::vector<uint8_t> z;
    for (size_t p = 8; p + 12 <= n;) {
        const uint32_t len = be32(d + p);
        if (p + 12 + len > n) throw std::runtime_error("truncated chunk");
        const uint8_t *type = d + p + 4, *body = d + p + 8;
        if (!std::memcmp(type, "IHDR", 4)) {
            if (len < 13) throw std::runtime_error("bad IHDR");
            img.w = static_cast<int>(be32(body));
            img.h = static_cast<int>(be32(body + 4));
            depth = body[8];
            ctype = body[9];
            if (body[12] != 0) throw std::runtime_error("interlaced PNG not supported");
        } else if (!std::memcmp(type, "IDAT", 4))
            z.insert(z.end(), body, body + len);
        else if (!std::memcmp(type, "IEND", 4))
            break;
        p += 12 + len;
    }
    if (img.w <= 0 || img.h <= 0 || img.w > 16384 || img.h > 16384) throw std::runtime_error("bad PNG size");
    int channels;
    switch (ctype) {
    case 0: channels = 1; break;
    case 2: channels = 3; break;
    case 3: channels = 1; break;
    case 4: channels = 2; break;
    case 6: channels = 4; break;
    default: throw std::runtime_error("bad colour type");
    }
    if (ctype == 3 ? (depth != 1 && depth != 2 && depth != 4 && depth != 8) : depth != 8)
        throw std::runtime_error("unsupported bit depth " + std::to_string(depth));
    const size_t bits = static_cast<size_t>(channels) * depth;
    const size_t stride = (static_cast<size_t>(img.w) * bits + 7) / 8, bpp = std::max<size_t>(1, bits / 8);
    std::vector<uint8_t> raw((stride + 1) * img.h);
    uLongf out = static_cast<uLongf>(raw.size());
    if (uncompress(raw.data(), &out, z.data(), static_cast<uLong>(z.size())) != Z_OK || out != raw.size())
        throw std::runtime_error("bad image data");
    std::vector<uint8_t> prev(stride, 0), cur(stride);
    if (ctype == 3) img.indexed = true, img.idx.resize(static_cast<size_t>(img.w) * img.h);
    else img.rgba.resize(static_cast<size_t>(img.w) * img.h);
    for (int y = 0; y < img.h; ++y) {
        const uint8_t f = raw[y * (stride + 1)];
        const uint8_t *s = &raw[y * (stride + 1) + 1];
        for (size_t x = 0; x < stride; ++x) {
            const int a = x >= bpp ? cur[x - bpp] : 0, b = prev[x], c = x >= bpp ? prev[x - bpp] : 0;
            int v = s[x];
            switch (f) {
            case 0: break;
            case 1: v += a; break;
            case 2: v += b; break;
            case 3: v += (a + b) / 2; break;
            case 4: v += paeth(a, b, c); break;
            default: throw std::runtime_error("bad filter");
            }
            cur[x] = static_cast<uint8_t>(v);
        }
        for (int x = 0; x < img.w; ++x) {
            const size_t o = static_cast<size_t>(y) * img.w + x;
            if (ctype == 3) {
                const size_t bit = static_cast<size_t>(x) * depth;
                img.idx[o] = static_cast<uint8_t>((cur[bit / 8] >> (8 - depth - bit % 8)) & ((1u << depth) - 1));
            } else {
                const uint8_t *q = &cur[static_cast<size_t>(x) * channels];
                uint32_t r, g, bl, al = 255;
                if (channels <= 2) { r = g = bl = q[0]; if (channels == 2) al = q[1]; }
                else { r = q[0]; g = q[1]; bl = q[2]; if (channels == 4) al = q[3]; }
                img.rgba[o] = r | g << 8 | bl << 16 | al << 24;
            }
        }
        prev.swap(cur);
    }
    return img;
}
}
