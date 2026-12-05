#pragma once
#include <string>
#include <vector>

namespace cvs2::recomp {
struct GameConfig {
    std::string disc, elf_path, save_dir;
    std::string save;   // P160: the native game's save folder (game.ini save=), kept when the settings are written
    std::string image;  // P97: non-empty when disc is an ISO 9660 image (then elf_path == image)
    int width = 960, height = 720;
    bool audio = true, help = false;
    std::string input = "both";
    // P99 video options (presentation only, except deinterlace, which picks the woven frame the player shows)
    bool fullscreen = false, integer_scale = false, linear = true, vsync = true, hidpi = true;
    std::string aspect = "4:3", deinterlace = "adaptive";
    std::string render_scale = "auto";  // P143: 1 (CPU raster frame), 2-5 or fit (GS GPU backend frame);
                                        // P141: auto (saved for 1) = the enabled render plugin's scale, else 1
    // P141 plugins (plugins.h): --plugins off skips them for one run, --plugins list prints them and exits
    bool plugins = true;
    std::vector<std::string> plugin_log;   // written to game.log by open_game_log
};
GameConfig load_game_config(int argc, char **argv);
void save_game_config(GameConfig &);  // P99: on exit, with the window size and fullscreen state
void open_game_log(const GameConfig &);
void check_game_disc(const GameConfig &);
void game_error(const std::string &);
}
