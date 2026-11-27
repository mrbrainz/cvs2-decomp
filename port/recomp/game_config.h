#pragma once
#include <string>

namespace cvs2::recomp {
struct GameConfig {
    std::string disc, elf_path, save_dir;
    std::string image;  // P97: non-empty when disc is an ISO 9660 image (then elf_path == image)
    int width = 960, height = 720;
    bool audio = true, help = false;
    std::string input = "both";
    // P99 video options (presentation only, except deinterlace, which picks the woven frame the player shows)
    bool fullscreen = false, integer_scale = false, linear = true, vsync = true, hidpi = true;
    std::string aspect = "4:3", deinterlace = "adaptive";
    std::string render_scale = "1";   // P143: 1 (CPU raster frame), 2-5 or fit (GS GPU backend frame)
};
GameConfig load_game_config(int argc, char **argv);
void save_game_config(GameConfig &);  // P99: on exit, with the window size and fullscreen state
void open_game_log(const GameConfig &);
void check_game_disc(const GameConfig &);
void game_error(const std::string &);
}
