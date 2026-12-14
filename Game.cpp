//游戏流程与界面实现

#include <iostream>
#include <iomanip>
#include <string>
#include <string_view>
#include <cstdlib>

#include "Game.h"

inline void clear_screen()
{
    std::cout<<"\x1B[2J\x1B[H";
}

void Game::restart()
{
    board_=Board{};//新棋盘
    over_=false;
}

void Game::print_board() const
{
    auto const &g=board_.grid();//获取格子

    std::cout<<"\n Score:"<<board_.score()<<"\n\n";
    std::cout<<std::string(5*N+1,'-')<<"\n";//横向分隔符
    
    for (auto const &row:g)
    {
        std::cout<<"|";
        for (auto i:row)
        {
            if (i==0)
            {
                std::cout<<std::setw(5)<<' ';
            } else
            {
                std::cout<<std::setw(5)<<i;
            }
        }
        std::cout<<"|\n";
    }
    std::cout<<std::string(5*N+1,'-')<<"\n\n";
}

#ifdef _WIN32
#include <conio.h>
#endif

std::string Game::read_key() const 
{
    #ifdef _WIN32
    int ch = _getch();
    // 如果是 0 或 224(0xE0)，说明是方向键或功能键
    if (ch==27)
    {
        return "Q";
    }

    if (ch==0||ch==224) {
        int ext=_getch(); // 再读一次拿真实代码
        switch (ext) {
            case 72: return "UP";
            case 80: return "DOWN";
            case 75: return "LEFT";
            case 77: return "RIGHT";
        }
    }
    // 普通字符（如 w, a, s, d, q）
    return std::string(1, static_cast<char>(ch));
    #else
    std::string str;
    std::cin>>str;
    return str;
    #endif
}

void Game::run()
{
    while (true)
    {
        clear_screen();
        print_board();

        if (!board_.can_move())
        {
            std::cout<<"Game Over!\n输入R重新开始  输入Q退出游戏";
            while (true)
            {
                auto key=read_key();

                //C++17的view零拷贝比较，高效安全
                std::string_view k {key};
                if (k=="R"||k=="r")
                {
                    restart();
                    break;
                } else if (k=="Q"||k=="q")
                {
                    return;
                } else
                {   
                    std::cout<<"请输入R或Q!";
                }
            }
            continue;
        } else
        {
            std::cout<<"请输入WSAD移动,按Q退出";
            auto key=read_key();

            std::string_view k {key};
            if (k=="Q"||k=="q")
            {
                break;
            } else if (k=="W"||k=="w"||k=="UP")
            {
                board_.move(Direction::Up);
            } else if (k=="S"||k=="s"||k=="DOWN")
            {
                board_.move(Direction::Down);
            } else if (k=="A"||k=="a"||k=="LEFT")
            {
                board_.move(Direction::Left);
            } else if (k=="d"||k=="D"||k=="RIGHT")
            {
                board_.move(Direction::Right);
            } else
            {
                continue;
            }
        }
    }
}