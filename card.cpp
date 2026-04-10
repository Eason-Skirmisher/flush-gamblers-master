#include "card.hh"
#include <algorithm>

Card::Card(Suit suit, Rank rank):
    _suit(suit),
    _rank(rank)
{
}

Card::Suit Card::getSuit() const
{
    return _suit;
}

Card::Rank Card::getRank() const
{
    return _rank;
}

int Card::getValue() const
{
    return static_cast<int>(_rank);
}

bool Card::operator==(const Card& other) const
{
    return _rank == other._rank;
}

bool Card::operator<(const Card& other) const
{
    return getValue() < other.getValue();
}

bool Card::operator>(const Card& other) const
{
    return getValue() > other.getValue();
}

std::ostream& operator<<(std::ostream& os, const Card& card)
{
    switch (card.getSuit())
    {
        case Card::Suit::Hearts:   os << "♥"; break;
        case Card::Suit::Diamonds: os << "♦"; break;
        case Card::Suit::Clubs:    os << "♣"; break;
        case Card::Suit::Spades:   os << "♠"; break;
    }
    
    switch (card.getRank())
    {
        case Card::Rank::Two:   os << "2"; break;
        case Card::Rank::Three: os << "3"; break;
        case Card::Rank::Four:  os << "4"; break;
        case Card::Rank::Five:  os << "5"; break;
        case Card::Rank::Six:   os << "6"; break;
        case Card::Rank::Seven: os << "7"; break;
        case Card::Rank::Eight: os << "8"; break;
        case Card::Rank::Nine:  os << "9"; break;
        case Card::Rank::Ten:   os << "10"; break;
        case Card::Rank::Jack:  os << "J"; break;
        case Card::Rank::Queen: os << "Q"; break;
        case Card::Rank::King:  os << "K"; break;
        case Card::Rank::Ace:   os << "A"; break;
    }
    
    return os;
}