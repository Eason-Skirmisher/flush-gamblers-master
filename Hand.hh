#pragma once

#include "card.hh"
#include <vector>
#include <iostream>

class Hand
{
public:
    Hand();
    Hand(const Hand& other);
    Hand&   operator=(const Hand& other);
    ~Hand();

    void    addCard(const Card& card);
    int     size() const;
    bool    isEmpty() const;

    friend std::ostream& operator<<(std::ostream& os, const Hand& hand);

    // 获取第 index 张牌（只读）
    const Card& getCard(int index) const { return _cards.at(index); }

    // 清空手牌
    void clear() { _cards.clear(); }

private:
    std::vector<Card> _cards;
};