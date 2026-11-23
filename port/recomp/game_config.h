#pragma once
#include <string>

namespace cvs2::recomp {
struct GameConfig {
    std::string disc, elf_path, save_dir;
    int width = 960, height = 720;
    bool audio = true, help = false;
    std::string input = "both";
};
GameConfig load_game_config(int argc, char **argv);
void open_game_log(const GameConfig &);
void check_game_disc(const GameConfig &);
void game_error(const std::string &);
}
