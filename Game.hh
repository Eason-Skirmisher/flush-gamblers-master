#pragma once

#include "Card.hh"
#include "Player.hh"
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
    const int MIN_BET = 100;

    void init_player();                    // 添加 Kristenpire
    void playRound();                      // 重写：单局发牌 + 三回合行动 + 结算
    void bettingRound(int& current_bet, int max_rounds); // 新增：三回合制下注轮
    void ultimateShowdown();               // 新增：终极决战
    void awardPotToWinner(Player* winner);  // 新增：更清晰的语义
    void showdownAndAward();
    void showRanking() const;
    void removeBrokePlayers();
};