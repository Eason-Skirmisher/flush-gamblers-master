// rule.hh
#pragma once

#include <vector>
#include "card.hh"

// 前向声明 Player 结构体
struct Player;

// 给牌型取名，编序号（按大小顺序）
enum class HandType { 
    HighCard,       // 散牌
    Pair,           // 对子
    Straight,       // 顺子
    Flush,          // 同花
    StraightFlush,  // 同花顺
    Leopard         // 豹子
};

// 牌型结构体：将牌型判断所有结果包含
struct HandResult {
    HandType type;
    int      points;    // 综合分值（用于快速比较）
    int      first;     // 最大牌点数
    int      second;    // 中间牌点数
    int      third;     // 最小牌点数
    bool     isFlush;   // 是否同花（用于同牌型比较）
};

class Rule {
public:
    // 判断牌型
    static HandResult evaluateHand(const std::vector<Card>& hand);
    
    // 比较两张牌的大小（先比点数，点数相同比花色）
    static bool isCardGreater(const Card& a, const Card& b);
    
    // 比较多名玩家，返回赢家ID
    static int comparePlayers(const Player players[], 
                              const std::vector<int>& active_players);
    
    // 将手牌按点数从大到小排序
    static void sortHand(std::vector<Card>& hand);
};