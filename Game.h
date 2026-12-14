//游戏流程与界面声明

#pragma once

#include "Board.h"
#include <string>

class Game {
public:
    Game()=default;
    void run();
    std::string read_key() const;

private:
    Board board_;
    bool over_;

    void print_board() const;
    void restart();
};