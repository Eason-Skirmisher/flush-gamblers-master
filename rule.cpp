#include "rule.hh"
#include <vector>
#include <string>

using namespace std

static int cardvalue(const Card&a)
{
    switch (a.getRank())
    {  
        case Card::Rank::Two: return 1; 
        case Card::Rank::Three: return 13; 
        case Card::Rank::Four:  return 2;
        case Card::Rank::Five:  return 3;
        case Card::Rank::Six:   return 4;
        case Card::Rank::Seven: return 5;
        case Card::Rank::Eight: return 6;
        case Card::Rank::Nine:  return 7;
        case Card::Rank::Ten:   return 8;
        case Card::Rank::Jack:  return 9;
        case Card::Rank::Queen: return 10;
        case Card::Rank::King:  return 11;
        case Card::Rank::Ace:   return 12;
        default: return 0;
    }
}

void rule::sort_Hand(std::vector<Card>&hand)
{
    sort(hand.begin(),hand.end(),[&](const Card&b,const Card&c))
    {
        return cardvalue(b)<cardvalue(c)
    };
}

bool rule::isbigger(const Card&b,const Card&c)
{
    return cardvalue(b)>cardvalue(c);
}
      
static bool is_straight(const std::vector<Card>&hand)
{
    std::vector<int> r;
    for(auto&c:hand)
    {
        r.push_back(cardvalue(c));
    }
    sort(r.begin(),r.end());
    int a=r[0],b=r[1],c=r[2];
    bool normal=(c==b+1&&b==a+1);
    bool a23=(a==1&&b==12&&c==13); 
    bool qka = (a == 10 && b == 11 && c == 12);
    return normal || a23 || qka;
}

HandResult rule::evaluateHand(const std::vector<Card>&hand)
{
    HandResult result{
        std::vector<Card> sorted_hand=hand;
        sorthand(sorted_hand);
        int r0 = (int)sorted_hand[0].rank;
    int r1 = (int)sorted_hand[1].rank;
    int r2 = (int)sorted_hand[2].rank;

    int s0 = (int)sorted_hand[0].suit;
    int s1 = (int)sorted_hand[1].suit;
    int s2 = (int)sorted_hand[2].suit;

    // 存入比牌用的点数
    res.first  = getCardValue(sorted_hand[0]);
    res.second = getCardValue(sorted_hand[1]);
    res.third  = getCardValue(sorted_hand[2]);

    bool leopard    = (r0 == r1 && r1 == r2);
    bool flush      = (s0 == s1 && s1 == s2);
    bool straight   = isStraight(sorted_hand);
    bool pair       = (r0 == r1) || (r1 == r2);

    // 牌型优先级
    if (leopard)         res.type = HandType::Leopard;
    else if (straight && flush) res.type = HandType::StraightFlush;
    else if (flush)       res.type = HandType::Flush;
    else if (straight)    res.type = HandType::Straight;
    else if (pair)        res.type = HandType::Pair;
    else                  res.type = HandType::HighCard;

    return result;
    }
}
static int compareSameType(const HandResult& a, const HandResult& b) {
    if (a.type == HandType::Leopard     ||
        a.type == HandType::StraightFlush||
        a.type == HandType::Flush       ||
        a.type == HandType::Straight    ||
        a.type == HandType::HighCard)
    {
        if (a.third  != b.third)  return a.third > b.third ? 1 : -1;
        if (a.second != b.second) return a.second > b.second ? 1 : -1;
        if (a.first  != b.first)  return a.first > b.first ? 1 : -1;
        return 0;
    }

    if (a.type == HandType::Pair) {
        int pairA = (a.first == a.second) ? a.second : a.second;
        int pairB = (b.first == b.second) ? b.second : b.second;
        if (pairA != pairB) return pairA > pairB ? 1 : -1;

        int singleA = (a.first == a.second) ? a.third : a.first;
        int singleB = (b.first == b.second) ? b.third : b.first;
        return singleA > singleB ? 1 : -1;
    }
    return 0;
}

// ====================== 比较玩家，返回赢家下标 ======================
int rule::comparepalyer(const Player players[], const std::vector<int>& active_players) {
    if (active_players.empty()) return -1;

    int winner = active_players[0];
    HandResult best = evaluateHand(players[winner].hand);

    for (int idx : active_players) {
        HandResult curr = evaluateHand(players[idx].hand);
        if ((int)curr.type > (int)best.type) {
            best = curr;
            winner = idx;
        } else if ((int)curr.type == (int)best.type) {
            if (compareSameType(curr, best) > 0) {
                best = curr;
                winner = idx;
            }
        }
    }
    return winner;
}
