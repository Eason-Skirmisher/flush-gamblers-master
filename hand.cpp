#include "Hand.hh"

Hand::Hand() {
}

Hand::Hand(const Hand& other) {
    _cards = other._cards;
}

Hand& Hand::operator=(const Hand& other) {
    if (this != &other) {
        _cards = other._cards;
    }
    return *this;
}

Hand::~Hand() {
}

void Hand::addCard(const Card& card) {
    _cards.push_back(card);
}

int Hand::size() const {
    return _cards.size();
}

bool Hand::isEmpty() const {
    return _cards.empty();
}

std::ostream& operator<<(std::ostream& os, const Hand& hand) {
    for (const auto& card : hand._cards) {
        os << card << " ";
    }
    return os;
}