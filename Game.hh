#pragma once

#include "card.hh"
#include "player.hh"
#include "ui.hh"
#include "rule.hh"

#include <vector>
#include <algorithm>//排名需要用的sort函数

class Game {

private:
    std::vector<Player> game_players;//声明game_players只能用来装<Player>里面的对象！所以一出现game_player则会自动调用player里面的内容

    void init_player();
    void dealCards(Deck& deck);//Deck太大了，加上&引用，就可以直接使用，而非复制
    void bettingRound();
    int settleRound(Deck& deck);//返回赢家id
    void showRank();

public:
    Game();
    void run();
}