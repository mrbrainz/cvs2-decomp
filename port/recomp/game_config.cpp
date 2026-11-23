#include "game_config.h"
extern "C" {
#include "port_host.h"
}
#if __has_include(<SDL3/SDL.h>)
#include <SDL3/SDL.h>
#define CVS2_GAME_HAS_SDL 1
#endif
#ifdef __APPLE__
#include <CommonCrypto/CommonDigest.h>
#else
#include <openssl/sha.h>
#endif
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <cstdio>
#include <cstdlib>

namespace cvs2::recomp {
namespace fs = std::filesystem;
namespace {
constexpr char expected_elf[] = "46ab088ecadb7b4542c397bdd63747931260dbc040f08fa2fca8593e3e1dad2d";
std::string trim(std::string s) {
    const auto b = s.find_first_not_of(" \t\r\n");
    if (b == std::string::npos) return {};
    return s.substr(b, s.find_last_not_of(" \t\r\n") - b + 1);
}
std::string digest(const std::string &path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) throw std::runtime_error("Missing game ELF: " + path);
    unsigned char hash[32];
    char block[65536];
#ifdef __APPLE__
    CC_SHA256_CTX ctx; CC_SHA256_Init(&ctx);
    while (in.read(block, sizeof block) || in.gcount()) CC_SHA256_Update(&ctx, block, static_cast<CC_LONG>(in.gcount()));
    CC_SHA256_Final(hash, &ctx);
#else
    SHA256_CTX ctx; SHA256_Init(&ctx);
    while (in.read(block, sizeof block) || in.gcount()) SHA256_Update(&ctx, block, static_cast<size_t>(in.gcount()));
    SHA256_Final(hash, &ctx);
#endif
    if (in.bad()) throw std::runtime_error("Could not read game ELF: " + path);
    char out[65];
    for (int i = 0; i < 32; ++i) std::snprintf(out + i * 2, 3, "%02x", hash[i]);
    return out;
}
void set_value(GameConfig &c, const std::string &key, const std::string &value) {
    if (key == "disc") c.disc = value;
    else if (key == "window") {
        int w = 0, h = 0;
        if (std::sscanf(value.c_str(), "%dx%d", &w, &h) != 2 || w < 320 || h < 240 || w > 7680 || h > 4320)
            throw std::runtime_error("Invalid window size: " + value);
        c.width = w; c.height = h;
    } else if (key == "audio") {
        if (value != "on" && value != "off") throw std::runtime_error("Audio must be on or off");
        c.audio = value == "on";
    } else if (key == "input") {
        if (value != "both" && value != "keyboard" && value != "gamepad")
            throw std::runtime_error("Input must be both, keyboard or gamepad");
        c.input = value;
    } else throw std::runtime_error("Unknown setting: " + key);
}
}
GameConfig load_game_config(int argc, char **argv) {
    GameConfig c;
    c.save_dir = port_save_dir();
    const fs::path settings = fs::path(c.save_dir) / "game.ini";
    std::ifstream in(settings);
    for (std::string line; std::getline(in, line);) {
        line = trim(line);
        if (line.empty() || line[0] == '#') continue;
        auto eq = line.find('=');
        if (eq == std::string::npos) throw std::runtime_error("Invalid setting in " + settings.string());
        set_value(c, trim(line.substr(0, eq)), trim(line.substr(eq + 1)));
    }
    if (c.disc.empty()) c.disc = "disc";
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--help") {
            std::cout << "Usage: cvs2 [--disc DIR] [--window WxH] [--audio on|off] [--input both|keyboard|gamepad]\n";
            c.help = true; return c;
        }
        if (arg.size() < 3 || arg.substr(0, 2) != "--" || ++i == argc)
            throw std::runtime_error("Invalid option: " + arg);
        set_value(c, arg.substr(2), argv[i]);
    }
    fs::create_directories(c.save_dir);
    std::ofstream out(settings, std::ios::trunc);
    if (!out) throw std::runtime_error("Cannot write settings: " + settings.string());
    out << "# Capcom vs. SNK 2 game settings\n";
    out << "disc=" << c.disc << "\nwindow=" << c.width << 'x' << c.height
        << "\naudio=" << (c.audio ? "on" : "off") << "\ninput=" << c.input << '\n';
    if (!out) throw std::runtime_error("Cannot save settings: " + settings.string());
    c.elf_path = (fs::path(c.disc) / "SLUS_202.46").string();
    setenv("PORT_WINDOW_SIZE", (std::to_string(c.width) + "x" + std::to_string(c.height)).c_str(), 1);
    setenv("PORT_INPUT", c.input.c_str(), 1);
    setenv("CVS2_SOUND", c.audio ? "1" : "0", 1);
    return c;
}
void open_game_log(const GameConfig &c) {
    const auto path = (fs::path(c.save_dir) / "game.log").string();
    if (!std::freopen(path.c_str(), "a", stdout) || !std::freopen(path.c_str(), "a", stderr))
        throw std::runtime_error("Cannot open game log: " + path);
    std::cout << "Starting game, disc=" << c.disc << std::endl;
}
void check_game_disc(const GameConfig &c) {
    if (!fs::is_directory(fs::path(c.disc) / "PS2"))
        throw std::runtime_error("Missing disc data in " + c.disc + " (expected PS2 directory)");
    if (digest(c.elf_path) != expected_elf)
        throw std::runtime_error("Wrong game ELF hash: " + c.elf_path + " (expected SLUS-20246)");
}
void game_error(const std::string &message) {
    std::cerr << message << std::endl;
#ifdef CVS2_GAME_HAS_SDL
    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Capcom vs. SNK 2", message.c_str(), nullptr);
#endif
}
}
