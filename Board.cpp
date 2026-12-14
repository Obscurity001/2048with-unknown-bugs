//棋盘逻辑实现

#include "Board.h"
#include <algorithm>
#include <utility>

Board::Board():
    rng_{std::random_device{}()}
    {
        spawn();
        spawn();//生成两个数字
    }

void Board::spawn() 
{
    //遍历棋盘找空格
    std::vector<std::pair<int,int>> empty;            
    for (int i=0;i!=N;i++)
    {
        for (int j=0;j!=N;j++)
        {
            if (grid_[i][j]==0)
            {
                empty.emplace_back(i,j);
            }
        }
    }
    
    if (empty.empty())//棋盘满了
    {
        return;
    }

    //结构化绑定解构i和j,然后随机选一个空格子,然后随机生成一个数字（10% 4;90% 2)
    auto [i,j]=empty[rng_()%empty.size()];
    if (rng_()%10==0)
    {
        grid_[i][j]=4;
    } 
    else
    {
        grid_[i][j]=2;
    }
}

//我的想法：去零，合并，左移
//但实际上2048单次移动只会合并一次
//更好的棋盘逻辑：去零，合并，补零
bool Board::slide(std::array<int,N> &row)//这是操作后滑动的过程
{
    //去零
    std::array<int,N> temp {};
    int pos {0};
    for (auto i:row)
    {
        if (i!=0)
        {
            temp[pos]=i;
            pos++;
        }
    }

    //合并相邻且相同的数字
    for (int i=0;i!=N-1;i++)
    {
        if (temp[i]!=0&&temp[i]==temp[i+1])
        {
            temp[i]=temp[i]*2;
            temp[i+1]=0;
            score_=score_+temp[i];//算分
        }
    }                
    
    //再次去零
    std::array<int,N> result {};
    pos=0;
    for (auto i:temp)
    {
        if (i!=0)
        {
            result[pos]=i;
            pos++;
        }
    }

    //判断移动是否有效
    bool changed=(result!=row);
    row=result;

    return changed;
}

bool Board::move(Direction direction)//这是执行按键操作
{
    bool changed=false;//记录是否变化

    switch(direction)
    {
        case (Direction::Left):
            for (auto &row:grid_)//遍历每一行
            {
                changed=changed|slide(row);
            }
        break;

        case (Direction::Right):
            for (auto &row:grid_)
            {
                std::reverse(row.begin(),row.end());
                changed=changed|slide(row);
                std::reverse(row.begin(),row.end());
            }
        break;

        case (Direction::Up):
            for (int i=0;i!=N;i++)
            {
                std::array<int,N> column;
                for (int j=0;j!=N;j++)
                {
                    column[j]=grid_[j][i];
                }

                changed=changed|slide(column);

                for (int j=0;j!=N;j++)
                {
                    grid_[j][i]=column[j];
                }
            }
        break;

        case (Direction::Down):
            for (int i=0;i!=N;i++)
            {
                std::array<int,N> column;
                for (int j=0;j!=N;j++)
                {
                    column[j]=grid_[j][i];
                }
                std::reverse(column.begin(),column.end());

                changed=changed|slide(column);

                std::reverse(column.begin(),column.end());
                for (int j=0;j!=N;j++)
                {
                    grid_[j][i]=column[j];
                }
            }
        break;
    }

    //发生有效移动才会生成新数字
    if (changed) 
    {
        spawn();
    }

    return changed;
}

bool Board::can_move() const//判定游戏是否能继续
{
    for (int i=0;i!=N;i++)
    {
        for (int j=0;j!=N;j++)
        {
            //有空格
            if (grid_[i][j]==0)
            {
                return true;
            }

            //能合并
            if (i!=N-1&&grid_[i][j]==grid_[i+1][j])
            {
                return true;
            }
            if (j!=N-1&&grid_[i][j]==grid_[i][j+1])
            {
                return true;
            }
        }
    }

    return false;
}