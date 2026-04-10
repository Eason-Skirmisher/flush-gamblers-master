#pragma once//保护头文件

#include <string>
#include "Hand.hh"
#include "card.hh"

const int TOTAL_PLAYERS = 4;
const int CARDS_PER_HAND = 3;

struct Player 
{
    int id;
    std::string name;
    int chips;
    Hand hand;
    bool is_folded;
    int current_bet;

    bool is_lookcard;
    int bet_times;
    Player(int id_, const std::string& name_, int init_chips = 1000);//变量+下划线后缀 意为构造函数的参数名称！
    void resetRoundState();
};