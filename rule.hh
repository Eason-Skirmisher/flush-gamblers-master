// rule.hh
#pragma once

#include "card.hh"
#include "player.hh"
#include <vector>

// 牌型枚举（按大小排序）
enum class HandType {
    HighCard = 1,      // 散牌
    Pair = 2,          // 对子
    Straight = 3,      // 顺子
    Flush = 4,         // 同花
    StraightFlush = 5, // 同花顺
    Leopard = 6        // 豹子（三条）
};

// 牌型结果结构体
struct HandResult {
    HandType type;      // 牌型
    int points;         // 综合分值（用于比较）
    int first;          // 最大牌点数
    int second;         // 中间牌点数
    int third;          // 最小牌点数
    bool isFlush;       // 是否同花
    
    HandResult() : type(HandType::HighCard), points(0), first(0), second(0), third(0), isFlush(false) {}
};

class Rule {
public:
    // 排序手牌（从大到小）
    static void sortHand(std::vector<Card>& hand);
    
    // 比较两张牌的大小
    static bool isCardGreater(const Card& a, const Card& b);
    
    // 评估手牌，返回牌型及分值
    static HandResult evaluateHand(const std::vector<Card>& hand);
    
    // 比较多名玩家，返回赢家索引
    static int comparePlayers(const Player players[], const std::vector<int>& active_players);
};