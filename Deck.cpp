#include "Deck.hh"
#include <algorithm>   
#include <random>       
#include <ctime>   

Deck::Deck()
{
    reset(); 
}

// 洗牌：随机打乱剩余牌的顺序
void Deck::shuffle()
{
    static std::mt19937 rng(std::time(nullptr));

    std::shuffle(_cards.begin(), _cards.end(), rng);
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