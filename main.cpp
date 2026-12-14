#include "Game.h"
#include <windows.h>

int main()
{
    //创建游戏实例
    SetConsoleOutputCP(65001);
    Game game;
    game.run();
}