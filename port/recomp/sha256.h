#pragma once
#include <cstddef>
#include <cstdint>
#include <string>

namespace cvs2::recomp {
std::string sha256_hex(const uint8_t *data, size_t size);
std::string sha256_file(const std::string &path);  // throws if unreadable
}
