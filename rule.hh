#pragma once
#include
#include "card.hh"

//enum:给牌型取名，编序号
enum class HandType{  
    HighCard ,       // 单张
    Pair,            // 对子
    Straight,        // 顺子
    Flush,           // 同花
    StraightFlush,   // 同花顺
    Leopard          // 豹子
 };

struct HandResult//牌型结构体：将牌型判断所有结果包含
{HandType type;
int points;
int first;
int sencond;
int third;
};

struct Player;
class rule{
public:
static HandResult evaluateHand(const std::vector<Card>&hand);
static bool isbigger (const Card&a,const Card&b);
static int comparepalyer(const Player players[],const std::vector<int>&active_players);
static void sorthand(std::vector<Card>&hand);
};
