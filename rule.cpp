// rule.cpp
#include "rule.hh"
#include <algorithm>
#include <vector>

// ==================== 辅助排序 ====================

void Rule::sortHand(std::vector<Card>& hand)
{
    // 按点数从大到小排序
    std::sort(hand.begin(), hand.end(),
              [](const Card& a, const Card& b) {
                  return a.getValue() > b.getValue();
              });
}

// ==================== 获取牌的点数值 ====================

int Rule::getCardValue(const Card& card)
{
    return card.getValue();  // Card 类已有 getValue() 方法
}

// ==================== 比较两张牌 ====================

bool Rule::isCardGreater(const Card& a, const Card& b)
{
    return a.getValue() > b.getValue();
}

// ==================== 判断是否为豹子 ====================

bool Rule::isLeopard(const std::vector<Card>& hand)
{
    if (hand.size() < 3) return false;
    return (hand[0].getValue() == hand[1].getValue() &&
            hand[1].getValue() == hand[2].getValue());
}

// ==================== 判断是否为同花 ====================

bool Rule::isFlush(const std::vector<Card>& hand)
{
    if (hand.size() < 3) return false;
    return (hand[0].getSuit() == hand[1].getSuit() &&
            hand[1].getSuit() == hand[2].getSuit());
}

// ==================== 判断是否为顺子 ====================

bool Rule::isStraight(const std::vector<Card>& hand)
{
    if (hand.size() < 3) return false;
    
    // 获取三个点数
    int v1 = hand[0].getValue();
    int v2 = hand[1].getValue();
    int v3 = hand[2].getValue();
    
    // 普通顺子：连续三个数
    if (v1 == v2 + 1 && v2 == v3 + 1) {
        return true;
    }
    
    // 特殊情况：A, 2, 3（A=14, 2=2, 3=3，需要特殊处理）
    if (v1 == 14 && v2 == 3 && v3 == 2) {
        return true;
    }
    
    return false;
}

// ==================== 判断是否为对子 ====================

bool Rule::isPair(const std::vector<Card>& hand, int& pairValue, int& kicker)
{
    if (hand.size() < 3) return false;
    
    int v1 = hand[0].getValue();
    int v2 = hand[1].getValue();
    int v3 = hand[2].getValue();
    
    // 前两张是对子
    if (v1 == v2) {
        pairValue = v1;
        kicker = v3;
        return true;
    }
    // 后两张是对子
    if (v2 == v3) {
        pairValue = v2;
        kicker = v1;
        return true;
    }
    // 第一张和第三张是对子（理论上排序后不会出现，但保留检查）
    if (v1 == v3) {
        pairValue = v1;
        kicker = v2;
        return true;
    }
    
    return false;
}

// ==================== 判断牌型（核心） ====================

HandResult Rule::evaluateHand(const std::vector<Card>& hand)
{
    HandResult result;
    
    // 先复制并排序手牌（从大到小）
    std::vector<Card> sortedHand = hand;
    sortHand(sortedHand);
    
    bool isLeopardFlag = isLeopard(sortedHand);
    bool isFlushFlag = isFlush(sortedHand);
    bool isStraightFlag = isStraight(sortedHand);
    
    // 1. 豹子（三张相同）
    if (isLeopardFlag) {
        result.type = HandType::Leopard;
        result.points = sortedHand[0].getValue() * 10000;  // 豹子分数 = 点数 * 10000
        result.compareValues = {sortedHand[0].getValue()};
        return result;
    }
    
    // 2. 同花顺
    if (isFlushFlag && isStraightFlag) {
        result.type = HandType::StraightFlush;
        // 特殊处理 A,2,3 顺子
        if (sortedHand[0].getValue() == 14 && 
            sortedHand[1].getValue() == 3 && 
            sortedHand[2].getValue() == 2) {
            result.points = 3 * 1000;  // 最小的顺子
            result.compareValues = {3};
        } else {
            result.points = sortedHand[0].getValue() * 1000;
            result.compareValues = {sortedHand[0].getValue()};
        }
        return result;
    }
    
    // 3. 金花（同花）
    if (isFlushFlag) {
        result.type = HandType::Flush;
        result.points = 0;
        result.compareValues = {
            sortedHand[0].getValue(),
            sortedHand[1].getValue(),
            sortedHand[2].getValue()
        };
        return result;
    }
    
    // 4. 顺子
    if (isStraightFlag) {
        result.type = HandType::Straight;
        // 特殊处理 A,2,3 顺子
        if (sortedHand[0].getValue() == 14 && 
            sortedHand[1].getValue() == 3 && 
            sortedHand[2].getValue() == 2) {
            result.points = 3 * 100;
            result.compareValues = {3};
        } else {
            result.points = sortedHand[0].getValue() * 100;
            result.compareValues = {sortedHand[0].getValue()};
        }
        return result;
    }
    
    // 5. 对子
    int pairValue, kicker;
    if (isPair(sortedHand, pairValue, kicker)) {
        result.type = HandType::Pair;
        result.points = pairValue * 100 + kicker;
        result.compareValues = {pairValue, kicker};
        return result;
    }
    
    // 6. 散牌
    result.type = HandType::HighCard;
    result.points = 0;
    result.compareValues = {
        sortedHand[0].getValue(),
        sortedHand[1].getValue(),
        sortedHand[2].getValue()
    };
    return result;
}

// ==================== 比较两副散牌 ====================

int Rule::compareHighCard(const std::vector<Card>& hand1,
                          const std::vector<Card>& hand2)
{
    // 已经按从大到小排序
    for (size_t i = 0; i < hand1.size(); ++i) {
        if (hand1[i].getValue() > hand2[i].getValue()) {
            return 1;  // hand1 赢
        } else if (hand1[i].getValue() < hand2[i].getValue()) {
            return -1; // hand2 赢
        }
    }
    return 0;  // 平局
}

// ==================== 比较多名玩家（PVP核心） ====================

int Rule::comparePlayers(const Player players[], 
                         const std::vector<int>& active_players)
{
    if (active_players.empty()) return -1;
    if (active_players.size() == 1) return active_players[0];
    
    int winner_id = active_players[0];
    HandResult bestResult = evaluateHand(players[winner_id].hand);
    
    for (size_t i = 1; i < active_players.size(); ++i)
    {
        int current_id = active_players[i];
        HandResult currentResult = evaluateHand(players[current_id].hand);
        
        // 先比较牌型
        if (static_cast<int>(currentResult.type) > 
            static_cast<int>(bestResult.type))
        {
            // 当前玩家牌型更大
            winner_id = current_id;
            bestResult = currentResult;
        }
        else if (static_cast<int>(currentResult.type) == 
                 static_cast<int>(bestResult.type))
        {
            // 牌型相同，比较具体点数
            bool currentWins = false;
            
            switch (currentResult.type)
            {
                case HandType::Leopard:
                case HandType::StraightFlush:
                case HandType::Straight:
                    // 比较最大点数
                    if (currentResult.compareValues[0] > 
                        bestResult.compareValues[0]) {
                        currentWins = true;
                    }
                    break;
                    
                case HandType::Flush:
                case HandType::HighCard:
                    // 逐个比较点数
                    for (size_t j = 0; j < currentResult.compareValues.size(); ++j)
                    {
                        if (currentResult.compareValues[j] > 
                            bestResult.compareValues[j]) {
                            currentWins = true;
                            break;
                        } else if (currentResult.compareValues[j] < 
                                   bestResult.compareValues[j]) {
                            break;
                        }
                    }
                    break;
                    
                case HandType::Pair:
                    // 先比对子，再比单张
                    if (currentResult.compareValues[0] > 
                        bestResult.compareValues[0]) {
                        currentWins = true;
                    } else if (currentResult.compareValues[0] == 
                               bestResult.compareValues[0]) {
                        if (currentResult.compareValues[1] > 
                            bestResult.compareValues[1]) {
                            currentWins = true;
                        }
                    }
                    break;
                    
                default:
                    break;
            }
            
            if (currentWins) {
                winner_id = current_id;
                bestResult = currentResult;
            }
        }
    }
    
    return winner_id;
}