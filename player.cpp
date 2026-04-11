#include "Player.hh"

Player::Player(int id_, const std::string& name_, int init_chips)
    : id(id_), name(name_), chips(init_chips), is_folded(false), current_bet(0), is_lookcard(false), bet_times(0) {}

void Player::resetRoundState() {
    is_folded = false;
    current_bet = 100;
    is_lookcard = true;
    bet_times = 0;
    hand.clear();//清空手牌，等待hand编写hand函数，未编写+实现
}