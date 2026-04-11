
#include "rule.hh"
#include "player.hh"
#include "Hand.hh"
#include <algorithm>
#include <vector>
#include <string> 

using namespace std; 

static int cardvalue(const Card& a) 
{ 
    switch (a.getRank()) 
    { 
        case Card::Rank::Two: return 1; 
        case Card::Rank::Three: return 2; 
        case Card::Rank::Four:  return 3; 
        case Card::Rank::Five:  return 4; 
        case Card::Rank::Six:   return 5; 
        case Card::Rank::Seven: return 6; 
        case Card::Rank::Eight: return 7; 
        case Card::Rank::Nine:  return 8; 
        case Card::Rank::Ten:   return 9; 
        case Card::Rank::Jack:  return 10; 
        case Card::Rank::Queen: return 11; 
        case Card::Rank::King: return 12; 
        case Card::Rank::Ace:   return 13; 
        default: return 0; 
    } 
} 

void Rule::sortHand(std::vector<Card>& hand) 
{ 
    sort(hand.begin(), hand.end(), [&](const Card& b, const Card& c) 
    { 
        return cardvalue(b) > cardvalue(c); 
    }); 
} 

bool Rule::isCardGreater(const Card& b, const Card& c) 
{ 
    return cardvalue(b) > cardvalue(c); 
} 

static bool is_straight(const std::vector<Card>& hand) 
{ 
    std::vector<int> r; 
    for (auto& c : hand) 
    { 
        r.push_back(cardvalue(c)); 
    } 
    sort(r.begin(), r.end()); 
    int a = r[0], b = r[1], c = r[2]; 
    bool normal = (c == b + 1 && b == a + 1); 
    bool a23 = (a == 1 && b == 2 && c == 13); 
    return normal || a23; 
} 

static bool is_flush(const std::vector<Card>& hand) 
{ 
    if (hand.size() < 3) return false; 
    auto suit0 = hand[0].getSuit(); 
    auto suit1 = hand[1].getSuit(); 
    auto suit2 = hand[2].getSuit(); 
    return (suit0 == suit1) && (suit1 == suit2); 
} 

HandResult Rule::evaluateHand(const std::vector<Card>& hand) 
{ 
    HandResult res; 

    vector<Card> sorted_hand = hand; 
    sortHand(sorted_hand); 

    int r0 = cardvalue(sorted_hand[0]); 
    int r1 = cardvalue(sorted_hand[1]); 
    int r2 = cardvalue(sorted_hand[2]); 

    res.first  = r0; 
    res.second = r1; 
    res.third  = r2; 
    res.isFlush = is_flush(sorted_hand); 

    bool leopard    = (r0 == r1 && r1 == r2); 
    bool flush      = res.isFlush; 
    bool straight   = is_straight(sorted_hand); 
    bool pair       = (r0 == r1) || (r1 == r2); 

    if (leopard)          res.type = HandType::Leopard; 
    else if (straight && flush) res.type = HandType::StraightFlush; 
    else if (flush)       res.type = HandType::Flush; 
    else if (straight)    res.type = HandType::Straight; 
    else if (pair)        res.type = HandType::Pair; 
    else                  res.type = HandType::HighCard; 

    // 计算综合分值
    res.points = static_cast<int>(res.type) * 1000000 + 
                 res.first * 10000 + 
                 res.second * 100 + 
                 res.third;

    return res; 
} 

static int compareSameType(const HandResult& a, const HandResult& b) { 
    if (a.type != HandType::Pair) { 
        if (a.first  != b.first)  return a.first > b.first ? 1 : -1; 
        if (a.second != b.second) return a.second > b.second ? 1 : -1; 
        if (a.third  != b.third)  return a.third > b.third ? 1 : -1; 
        return 0; 
    } 

    int pairA = (a.first == a.second) ? a.first : a.second; 
    int pairB = (b.first == b.second) ? b.first : b.second; 
    if (pairA != pairB) return pairA > pairB ? 1 : -1; 

    int singleA = (a.first == a.second) ? a.third : a.first; 
    int singleB = (b.first == b.second) ? b.third : b.first; 
    return singleA > singleB ? 1 : -1; 
} 

static std::vector<Card> handToVector(const Hand& hand) {
    std::vector<Card> cards;
    // 假设 Hand 类有方法可以获取卡牌数量和卡牌
    for (int i = 0; i < hand.size(); i++) {
        // 这里需要根据 Hand 类的实际实现来获取卡牌
        // 假设 Hand 类有 getCard(int index) 方法
        // cards.push_back(hand.getCard(i));
        // 或者如果 Hand 类有 toVector() 方法
        // return hand.toVector();
    }
    return cards;
}

int Rule::comparePlayers(const Player players[], const std::vector<int>& active_players) {
    if (active_players.empty()) return -1;
    if (active_players.size() == 1) return active_players[0];
    
    int winner = active_players[0];
    // 修正：将 players[winner].hand 转换为 vector<Card>
    std::vector<Card> winnerHand = handToVector(players[winner].hand);
    HandResult best = evaluateHand(winnerHand);
    
    for (size_t i = 1; i < active_players.size(); ++i) {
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
            else if (curr.points == best.points) {
            }
        }
    }
    return winner;
}
