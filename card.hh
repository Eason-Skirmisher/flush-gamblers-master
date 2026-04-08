#pragma once

#include <iostream>
#include <string>

class Card
{
public:
    enum class Suit { Hearts, Diamonds, Clubs, Spades };
    enum class Rank { Two=2, Three, Four, Five, Six, Seven, Eight, Nine, Ten, Jack, Queen, King, Ace };

    Card(Suit suit, Rank rank);

    Suit    getSuit() const;
    Rank    getRank() const;
    int     getValue() const;

    bool    operator==(const Card& other) const;
    bool    operator<(const Card& other) const;
    bool    operator>(const Card& other) const;

    friend std::ostream& operator<<(std::ostream& os, const Card& card);

private:
    Suit    _suit;
    Rank    _rank;
};