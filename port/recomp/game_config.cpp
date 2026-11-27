#include "game_config.h"
#include "disc_image.h"
extern "C" {
#include "port_host.h"
int port_gfx_window_state(int *w, int *h, int *fullscreen);
}
#if __has_include(<SDL3/SDL.h>)
#include <SDL3/SDL.h>
#define CVS2_GAME_HAS_SDL 1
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
std::string trim(std::string s) {
    const auto b = s.find_first_not_of(" \t\r\n");
    if (b == std::string::npos) return {};
    return s.substr(b, s.find_last_not_of(" \t\r\n") - b + 1);
}
bool on_off(const std::string &key, const std::string &value) {
    if (value != "on" && value != "off") throw std::runtime_error(key + " must be on or off");
    return value == "on";
}
const char *onoff(bool b) { return b ? "on" : "off"; }
void set_value(GameConfig &c, const std::string &key, const std::string &value) {
    if (key == "disc") c.disc = value;
    else if (key == "window") {
        int w = 0, h = 0;
        if (std::sscanf(value.c_str(), "%dx%d", &w, &h) != 2 || w < 320 || h < 240 || w > 7680 || h > 4320)
            throw std::runtime_error("Invalid window size: " + value);
        c.width = w; c.height = h;
    } else if (key == "audio") c.audio = on_off("Audio", value);
    else if (key == "input") {
        if (value != "both" && value != "keyboard" && value != "gamepad")
            throw std::runtime_error("Input must be both, keyboard or gamepad");
        c.input = value;
    } else if (key == "fullscreen") c.fullscreen = on_off("Fullscreen", value);
    else if (key == "aspect") {
        if (value != "4:3" && value != "stretch") throw std::runtime_error("Aspect must be 4:3 or stretch");
        c.aspect = value;
    } else if (key == "scale") {
        if (value != "fit" && value != "integer") throw std::runtime_error("Scale must be fit or integer");
        c.integer_scale = value == "integer";
    } else if (key == "filter") {
        if (value != "linear" && value != "nearest") throw std::runtime_error("Filter must be linear or nearest");
        c.linear = value == "linear";
    } else if (key == "vsync") c.vsync = on_off("Vsync", value);
    else if (key == "hidpi") c.hidpi = on_off("HiDPI", value);
    else if (key == "deinterlace") {
        if (value != "adaptive" && value != "weave" && value != "field")
            throw std::runtime_error("Deinterlace must be adaptive, weave or field");
        c.deinterlace = value;
    } else if (key == "render_scale") {
        if (value != "fit" && (value.size() != 1 || value[0] < '1' || value[0] > '5'))
            throw std::runtime_error("Render scale must be 1, 2, 3, 4, 5 or fit");
        c.render_scale = value;
    } else throw std::runtime_error("Unknown setting: " + key);
}
void write_settings(const GameConfig &c) {
    const fs::path settings = fs::path(c.save_dir) / "game.ini";
    fs::create_directories(c.save_dir);
    std::ofstream out(settings, std::ios::trunc);
    if (!out) throw std::runtime_error("Cannot write settings: " + settings.string());
    out << "# Capcom vs. SNK 2 game settings\n";
    out << "disc=" << c.disc << "\nwindow=" << c.width << 'x' << c.height
        << "\naudio=" << onoff(c.audio) << "\ninput=" << c.input << '\n';
    out << "# video (P99): fullscreen on|off (F11 or Cmd+Ctrl+F toggles), aspect 4:3|stretch, scale fit|integer,\n"
           "# filter linear|nearest, vsync on|off, hidpi on|off, deinterlace adaptive|weave|field,\n"
           "# render_scale 1|2|3|4|5|fit (P143: above 1 the GS GPU backend draws the frame at that multiple)\n";
    out << "fullscreen=" << onoff(c.fullscreen) << "\naspect=" << c.aspect
        << "\nscale=" << (c.integer_scale ? "integer" : "fit") << "\nfilter=" << (c.linear ? "linear" : "nearest")
        << "\nvsync=" << onoff(c.vsync) << "\nhidpi=" << onoff(c.hidpi) << "\ndeinterlace=" << c.deinterlace
        << "\nrender_scale=" << c.render_scale << '\n';
    if (!out) throw std::runtime_error("Cannot save settings: " + settings.string());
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
            std::cout << "Usage: cvs2 [--disc DIR|IMAGE.iso] [--window WxH] [--audio on|off] [--input both|keyboard|gamepad]\n"
                         "            [--fullscreen on|off] [--aspect 4:3|stretch] [--scale fit|integer]\n"
                         "            [--filter linear|nearest] [--vsync on|off] [--hidpi on|off]\n"
                         "            [--deinterlace adaptive|weave|field] [--render-scale 1|2|3|4|5|fit]\n"
                         "Testing (not saved): [--one-hp p1|p2|both] keeps that side at 1 vital,\n"
                         "            [--full-hp p1|p2|both] refills it every frame.\n"
                         "Settings are saved in game.ini. F11 or Cmd+Ctrl+F toggles fullscreen.\n";
            c.help = true; return c;
        }
        if (arg.size() < 3 || arg.substr(0, 2) != "--" || ++i == argc)
            throw std::runtime_error("Invalid option: " + arg);
        // P89 test aid, never saved to game.ini: --one-hp p2 (any hit KOs the enemy), --full-hp p1 (you never lose)
        if (arg == "--one-hp" || arg == "--full-hp") {
            setenv(arg == "--one-hp" ? "CVS2_TEST_ONE_HP" : "CVS2_TEST_FULL_HP", argv[i], 1);
            continue;
        }
        std::string key = arg.substr(2);
        if (key == "render-scale") key = "render_scale";
        set_value(c, key, argv[i]);
    }
    write_settings(c);
    // P97: --disc is an extracted folder (SLUS_202.46 + PS2/) or the disc image itself (ISO 9660).
    if (is_disc_image(c.disc)) c.image = c.elf_path = fs::absolute(c.disc).string();
    else c.elf_path = (fs::path(c.disc) / "SLUS_202.46").string();
    setenv("PORT_WINDOW_SIZE", (std::to_string(c.width) + "x" + std::to_string(c.height)).c_str(), 1);
    setenv("PORT_INPUT", c.input.c_str(), 1);
    setenv("CVS2_SOUND", c.audio ? "1" : "0", 1);
    // P99: read by port_gfx_present_frame (host_render.c) when the window opens and by the field weave (probe.cpp)
    setenv("PORT_FULLSCREEN", c.fullscreen ? "1" : "0", 1);
    setenv("PORT_ASPECT", c.aspect.c_str(), 1);
    setenv("PORT_SCALE", c.integer_scale ? "integer" : "fit", 1);
    setenv("PORT_FILTER", c.linear ? "linear" : "nearest", 1);
    setenv("PORT_VSYNC", c.vsync ? "1" : "0", 1);
    setenv("PORT_HIDPI", c.hidpi ? "1" : "0", 1);
    setenv("CVS2_WEAVE", c.deinterlace == "field" ? "0" : "1", 1);
    setenv("CVS2_DEINT", c.deinterlace == "adaptive" ? "1" : "0", 1);
    if (c.render_scale != "1") {   // P143: the GS GPU backend draws and presents the frame
        setenv("CVS2_GS_GPU", "on", 1);
        setenv("CVS2_GS_SCALE", c.render_scale.c_str(), 1);
    }
    return c;
}
// P99: on exit the window's windowed size (points) and fullscreen state are saved with the other settings.
void save_game_config(GameConfig &c) {
    int w = 0, h = 0, fs = 0;
    if (!port_gfx_window_state(&w, &h, &fs)) return;  // headless or no frame shown: nothing changed
    if (w >= 320 && h >= 240 && w <= 7680 && h <= 4320) { c.width = w; c.height = h; }
    c.fullscreen = fs != 0;
    try { write_settings(c); } catch (const std::exception &e) { std::cerr << e.what() << std::endl; }
}
void open_game_log(const GameConfig &c) {
    const auto path = (fs::path(c.save_dir) / "game.log").string();
    if (!std::freopen(path.c_str(), "a", stdout) || !std::freopen(path.c_str(), "a", stderr))
        throw std::runtime_error("Cannot open game log: " + path);
    std::cout << "Starting game, disc=" << c.disc << std::endl;
}
void check_game_disc(const GameConfig &c) {
    if (!c.image.empty()) {
        std::cout << "Disc image: " << check_disc_image(c.image) << std::endl;
        return;
    }
    if (!fs::exists(c.disc))
        throw std::runtime_error("No disc found at " + c.disc + ": pass --disc with your SLUS-20246 disc image "
                                 "(.iso) or its extracted folder");
    if (!fs::is_directory(fs::path(c.disc) / "PS2"))
        throw std::runtime_error("Missing disc data in " + c.disc + " (expected PS2 directory)");
    const auto elf = read_game_elf(c.elf_path);
    if (sha256_hex(elf.data(), elf.size()) != expected_elf_sha256)
        throw std::runtime_error("Wrong game ELF hash: " + c.elf_path + " (expected SLUS-20246)");
}
void game_error(const std::string &message) {
    std::cerr << message << std::endl;
#ifdef CVS2_GAME_HAS_SDL
    if (!std::getenv("CVS2_NO_DIALOG"))  // P102 scripted report tests: no blocking message box
    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Capcom vs. SNK 2", message.c_str(), nullptr);
#endif
}
}
