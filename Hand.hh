#pragma once

#include "Card.hh"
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

private:
    std::vector<Card> _cards;
};