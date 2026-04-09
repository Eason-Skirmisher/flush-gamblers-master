#include "Deck.hh"
#include <algorithm>   
#include <random>       
#include <ctime>   
#include <chrono>

Deck::Deck()
{
    reset(); 
}

// 洗牌：随机打乱剩余牌的顺序
void Deck::shuffle()
{
    // 多源种子混合
    static std::random_device rd;
    static std::mt19937_64 rng(
        rd() ^                                                           // 硬件随机
        std::chrono::steady_clock::now().time_since_epoch().count() ^    // 纳秒级时间
        reinterpret_cast<std::uintptr_t>(&rng)                           // 内存地址随机化
    );
    
    // Fisher-Yates 洗牌算法 - 保证完全均匀随机
    for (int i = static_cast<int>(_cards.size()) - 1; i > 0; --i)
    {
        std::uniform_int_distribution<int> dist(0, i);
        int j = dist(rng);
        std::swap(_cards[i], _cards[j]);
    }
}
Card Deck::draw()
{
    Card topCard = _cards.back(); 
    _cards.pop_back();             
    return topCard;
}

void Deck::reset()
{
    _cards.clear();          
    _cards.reserve(52);       

    for (int s = 0; s < 4; ++s)
    {
        for (int r = 2; r <= 14; ++r)
        {
            Card::Suit suit = static_cast<Card::Suit>(s);
            Card::Rank rank = static_cast<Card::Rank>(r);
            _cards.emplace_back(suit, rank); 
        }
    }
}

bool Deck::isEmpty() const
{
    return _cards.empty();
}

int Deck::size() const
{
    return static_cast<int>(_cards.size());
}