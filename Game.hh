#pragma once

#include "card.hh"
#include "player.hh"
#include "Deck.hh"
#include <vector>


class Game {

public:
    Game();
    void run();

private:
    std::vector<Player> game_players;//声明game_players只能用来装<Player>里面的对象！所以一出现game_player则会自动调用player里面的内容
    Deck game_deck;//??
    int pot = 0;//??
    int round_count = 0;
    const int TOTAL_ROUNDS = 3;
    const int MIN_BET = 100;

    void init_player();
    void playRound();
    void bettingRound(int& current_bet);//变量？？
    int settleRound();//返回赢家id
    void showRanking() const;//why const??
    void removeBrokePlayers();
};