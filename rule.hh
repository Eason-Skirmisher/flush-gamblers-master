// rule.h
#pragma once

#include <vector>
#include "card.hh"
#include "player.hh"

// 牌型枚举 (按大小顺序排列，方便比较)
enum class HandType {
    HighCard = 0,      // 散牌
    Pair,              // 对子
    Straight,          // 顺子
    Flush,             // 金花（同花）
    StraightFlush,     // 同花顺（顺金）
    Leopard            // 豹子（三张相同）
};

// 牌型结构体（用于返回判断结果）
struct HandResult {
    HandType type;      // 牌型
    int points;         // 比较用的综合分值，用于解决不同牌型跨级比较
    std::vector<int> compareValues;  // 用于同牌型比较的值（从大到小）
};

class Rule {
public:
    // 1. 判定牌型（输入3张牌，返回牌型和分值）
    static HandResult evaluateHand(const std::vector<Card>& hand);
    
    // 2. 比较两张牌的大小（底层逻辑：A > K > Q > ... > 2）
    static bool isCardGreater(const Card& a, const Card& b);
    
    // 3. 比较两组牌（PVP核心）
    // players: 所有玩家数组
    // active_players: 当前参与比较的玩家ID列表
    // 返回值: 赢家的玩家ID
    static int comparePlayers(const Player players[], 
                              const std::vector<int>& active_players);
    
    // 4. 辅助排序（将手牌按点数从大到小排序）
    static void sortHand(std::vector<Card>& hand);
    
private:
    // 内部辅助函数：获取牌的点数值（2-14）
    static int getCardValue(const Card& card);
    
    // 内部辅助函数：判断是否为顺子
    static bool isStraight(const std::vector<Card>& hand);
    
    // 内部辅助函数：判断是否为同花
    static bool isFlush(const std::vector<Card>& hand);
    
    // 内部辅助函数：判断是否为豹子（三张相同）
    static bool isLeopard(const std::vector<Card>& hand);
    
    // 内部辅助函数：判断是否为对子
    static bool isPair(const std::vector<Card>& hand, int& pairValue, int& kicker);
    
    // 内部辅助函数：比较两副散牌
    static int compareHighCard(const std::vector<Card>& hand1,
                                const std::vector<Card>& hand2);
};