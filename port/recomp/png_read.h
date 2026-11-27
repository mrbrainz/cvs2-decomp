#pragma once
// P144: minimal PNG reader for texture pack images (zlib inflate, the five filters, no interlace). Palette images
// keep their indices (the player applies the live GS CLUT); greyscale, RGB and RGBA become RGBA8.
#include <cstdint>
#include <string>
#include <vector>

namespace cvs2::recomp {
struct PngImage {
    int w = 0, h = 0;
    bool indexed = false;          // colour type 3: idx holds one index a pixel (any bit depth 1-8)
    std::vector<uint8_t> idx;
    std::vector<uint32_t> rgba;    // otherwise: 0xAABBGGRR, as GS texels in memory order
};
// Decodes a PNG held in memory; throws std::runtime_error (unsupported: interlace, 16-bit, bad data).
PngImage read_png(const uint8_t *data, size_t size);
}
