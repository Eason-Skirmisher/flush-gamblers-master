// rule.cpp
#include "rule.hh"
#include "player.hh"
#include "Hand.hh"
#include <algorithm>
#include <vector>

using namespace std;

// ==================== 辅助函数：获取牌的点数值（2-14）====================
static int getCardValue(const Card& card)
{
    switch (card.getRank())
    {  
        case Card::Rank::Two:   return 2;
        case Card::Rank::Three: return 3;
        case Card::Rank::Four:  return 4;
        case Card::Rank::Five:  return 5;
        case Card::Rank::Six:   return 6;
        case Card::Rank::Seven: return 7;
        case Card::Rank::Eight: return 8;
        case Card::Rank::Nine:  return 9;
        case Card::Rank::Ten:   return 10;
        case Card::Rank::Jack:  return 11;
        case Card::Rank::Queen: return 12;
        case Card::Rank::King:  return 13;
        case Card::Rank::Ace:   return 14;
        default: return 0;
    }
}

// ==================== 辅助函数：获取花色的数值（用于比较）====================
static int getSuitValue(const Card& card)
{
    switch (card.getSuit())
    {
        case Card::Suit::Spades:   return 4;   // 黑桃最大
        case Card::Suit::Hearts:   return 3;
        case Card::Suit::Diamonds: return 2;
        case Card::Suit::Clubs:    return 1;
        default: return 0;
    }
}

// ==================== 将 Hand 对象转换为 vector<Card> ====================
static std::vector<Card> handToVector(const Hand& hand)
{
    std::vector<Card> cards;
    for (int i = 0; i < hand.size(); ++i) {
        cards.push_back(hand.getCard(i));
    }
    return cards;
}

// ==================== 排序手牌 ====================
void Rule::sortHand(std::vector<Card>& hand)
{
    sort(hand.begin(), hand.end(), 
        [](const Card& a, const Card& b) {
            return getCardValue(a) > getCardValue(b);
        });
}

// ==================== 比较两张牌 ====================
bool Rule::isCardGreater(const Card& a, const Card& b)
{
    int valA = getCardValue(a);
    int valB = getCardValue(b);
    
    if (valA != valB) {
        return valA > valB;
    }
    // 点数相同，比较花色
    return getSuitValue(a) > getSuitValue(b);
}

// ==================== 判断是否为顺子 ====================
static bool isStraight(const std::vector<Card>& hand)
{
    int v0 = getCardValue(hand[0]);
    int v1 = getCardValue(hand[1]);
    int v2 = getCardValue(hand[2]);
    
    // 普通顺子
    if (v0 == v1 + 1 && v1 == v2 + 1) {
        return true;
    }
    // 特殊情况：A, 2, 3（A=14, 2=2, 3=3）
    if (v0 == 14 && v2 == 2 && v1 == 3) {
        return true;
    }
    return false;
}

// ==================== 判断是否为同花 ====================
static bool isFlush(const std::vector<Card>& hand)
{
    return (hand[0].getSuit() == hand[1].getSuit() &&
            hand[1].getSuit() == hand[2].getSuit());
}

// ==================== 判断是否为豹子 ====================
static bool isLeopard(const std::vector<Card>& hand)
{
    return (getCardValue(hand[0]) == getCardValue(hand[1]) &&
            getCardValue(hand[1]) == getCardValue(hand[2]));
}

// ==================== 判断是否为对子，并返回对子值和单张值 ====================
static bool isPair(const std::vector<Card>& hand, int& pairValue, int& kicker)
{
    int v0 = getCardValue(hand[0]);
    int v1 = getCardValue(hand[1]);
    int v2 = getCardValue(hand[2]);
    
    if (v0 == v1) {
        pairValue = v0;
        kicker = v2;
        return true;
    }
    if (v1 == v2) {
        pairValue = v1;
        kicker = v0;
        return true;
    }
    return false;
}

// ==================== 核心：判断牌型 ====================
HandResult Rule::evaluateHand(const std::vector<Card>& hand)
{
    HandResult res;
    
    // 复制并排序
    vector<Card> sortedHand = hand;
    sortHand(sortedHand);
    
    // 获取点数
    int v0 = getCardValue(sortedHand[0]);
    int v1 = getCardValue(sortedHand[1]);
    int v2 = getCardValue(sortedHand[2]);
    
    // 获取花色信息
    bool flush = isFlush(sortedHand);
    bool straight = isStraight(sortedHand);
    bool leopard = isLeopard(sortedHand);
    int pairValue, kicker;
    bool hasPair = isPair(sortedHand, pairValue, kicker);
    
    // 保存点数（从大到小）
    res.first = v0;
    res.second = v1;
    res.third = v2;
    res.isFlush = flush;
    
    // 判断牌型并计算综合分值
    if (leopard) {
        res.type = HandType::Leopard;
        res.points = 1000000 + v0 * 10000;  // 豹子分 = 100万 + 点数*1万
    }
    else if (straight && flush) {
        res.type = HandType::StraightFlush;
        // 处理 A,2,3 顺子
        if (v0 == 14 && v2 == 2) {
            res.points = 800000 + 3 * 1000;  // 最小的顺子
        } else {
            res.points = 800000 + v0 * 1000;
        }
    }
    else if (flush) {
        res.type = HandType::Flush;
        res.points = 600000 + v0 * 10000 + v1 * 100 + v2;
    }
    else if (straight) {
        res.type = HandType::Straight;
        if (v0 == 14 && v2 == 2) {
            res.points = 400000 + 3 * 1000;
        } else {
            res.points = 400000 + v0 * 1000;
        }
    }
    else if (hasPair) {
        res.type = HandType::Pair;
        res.points = 200000 + pairValue * 10000 + kicker;
    }
    else {
        res.type = HandType::HighCard;
        res.points = v0 * 10000 + v1 * 100 + v2;
    }
    
    return res;
}

// ==================== 同牌型比较 ====================
static int compareSameType(const HandResult& a, const HandResult& b)
{
    // 先比较综合分值
    if (a.points != b.points) {
        return a.points > b.points ? 1 : -1;
    }
    
    // 分值相同，比较花色（仅对散牌、同花）
    if (a.type == HandType::HighCard || a.type == HandType::Flush) {
        return 0;  // 平局
    }
    
    return 0;  // 平局
}

// ==================== 比较多名玩家 ====================
int Rule::comparePlayers(const Player players[], const std::vector<int>& active_players)
{
    if (active_players.empty()) return -1;
    if (active_players.size() == 1) return active_players[0];
    
    int winner = active_players[0];
    // 修正：将 players[winner].hand 转换为 vector<Card>
    std::vector<Card> winnerHand = handToVector(players[winner].hand);
    HandResult best = evaluateHand(winnerHand);
    
    for (size_t i = 1; i < active_players.size(); ++i)
    {
        int idx = active_players[i];
        // 修正：将 players[idx].hand 转换为 vector<Card>
        std::vector<Card> currHand = handToVector(players[idx].hand);
        HandResult curr = evaluateHand(currHand);
        
        // 先比较牌型
        if (static_cast<int>(curr.type) > static_cast<int>(best.type)) {
            best = curr;
            winner = idx;
        }
        else if (static_cast<int>(curr.type) == static_cast<int>(best.type)) {
            // 同牌型，比较点数
            if (curr.points > best.points) {
                best = curr;
                winner = idx;
            }
            // 如果 points 也相同，再比较花色（可选）
            else if (curr.points == best.points) {
                // 比较最大牌的花色
                // 这里简化处理：认为平局，保留原赢家
            }
        }
    }
    
    return winner;
}