#pragma once

#include "card.hh"
#include <vector>

class Deck
{
public:
    Deck();

    void    shuffle();
    Card    draw();
    void    reset();
    bool    isEmpty() const;
    int     size() const;

private:
    std::vector<Card> _cards;
};