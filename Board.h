//棋盘数据与逻辑声明

#pragma once

#include <array>
#include <vector>
#include <random>
#include <cstdint>

inline constexpr int N {4};

//强类型枚举类
enum class Direction : uint8_t
{
    Up,Down,Left,Right
};

class Board
{
    public:
        Board();//初始化棋盘,是构造函数
        void spawn();//生成数字
        bool move(Direction direction);//返回棋盘是否变化
        [[nodiscard]] bool can_move() const;
        
        [[nodiscard]] auto const &grid() const
        {
            return grid_;
        }

        [[nodiscard]] int score() const
        {
            return score_;
        }

    private:
        std::array<std::array<int,N>,N> grid_{};//4*4全为0
        int score_ {0};
        std::mt19937 rng_;
        bool slide (std::array<int,N> &row);
};