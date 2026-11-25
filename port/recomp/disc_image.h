#pragma once
// P97: run from the user's own ISO 9660 disc image as well as from an extracted folder. Host code only (not
// included by generated bodies, so changing it never rebuilds them).
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

class PS2Runtime;

namespace cvs2::recomp {
// SHA-256 of the SLUS-20246 retail ELF (the game target refuses anything else).
extern const char expected_elf_sha256[];
// SHA-256 of the whole Redump SLUS-20246 image (CRC32 79595100); other images with the retail ELF are logged
// as unrecognised (data may differ, behaviour UNVERIFIED) and still run.
extern const char retail_image_sha256[];

std::string sha256_hex(const uint8_t *data, size_t size);
std::string sha256_file(const std::string &path);  // throws if unreadable
// A regular file that is not an ELF: treated as a disc image.
bool is_disc_image(const std::string &path);
// SLUS_202.46 from an ELF file, or from a disc image's root. Throws a message fit for the error dialog.
std::vector<uint8_t> read_game_elf(const std::string &path);
// Image checks for the error dialog: ISO 9660, holds SLUS_202.46 and PS2/AFS00..03.AFS, retail ELF hash.
// Returns a one-line identification for the log ("SLUS-20246 retail image (Redump)" or "unrecognised ...").
std::string check_disc_image(const std::string &image);
// Image mode in the runtime: IoPaths::cdImage = image (the runtime's sceCdRead reads unmapped LSNs from it) and
// sceCdSearchFile 0x10C600 answers from the image's directory with the real LSN and size. Also sets
// PORT_DISC_IMAGE for the host shims (ADXF, ELF tables). Returns the bindings installed (1).
int install_disc_image(PS2Runtime &runtime, const std::string &image);
// The image install_disc_image bound, or "" on the extracted-folder route.
const std::string &disc_image_path();
// A file's bytes from the image ("cdrom0:\\MODULES\\LIBSD.IRX;1", "PS2/AFS00.AFS"). Throws if missing.
std::vector<uint8_t> read_disc_file(const std::string &image, const std::string &path);
}
