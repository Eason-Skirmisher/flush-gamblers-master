#include "Game.hh"
#include "Deck.hh"
#include "rule.hh"
#include <iostream>

Game::Game() {
    init_player();
}

void Game::init_player() {
    //push_back手动，emplace_back自动，创建+放入   都为末尾
    game_players.emplace_back(1, "Akali", 10000000000);
    game_players.emplace_back(2, "Jesko", 1000);
    game_players.emplace_back(3, "Nancy", 1000);
    game_players.emplace_back(3, "Eason", 1000);
}

void Game::dealCards(Deck& deck) {
    //洗牌
    //发牌
}

int pot = 0;
void Game::bettingRound(){
    std::cout << "Begin to initial bet.(100$)";
    pot = 0;
    
    for (Player& P : game_players) {
        if (!P.is_giveup) {
            P.chips -= 100;
            pot += 100;
            std::cout << P.name << "bet 100$, current pot: " << pot << "\n";
        }
    }
}

int Game::settleRound(Deck& deck) {
    //创建的新类别，未弃牌人，即有效玩家
    std::vector<Player*> valid_players;
    for (Player& P : game_players) {
        //筛选是否弃牌
        if (!P.is_giveup) {
            //未弃牌的设置为有效玩家
            valid_players.push_back(&P);
        }
    }
    //Rule rule;
    while(valid_players.size() > 1) {
        for (int i = 0; i < valid_players.size();i++) {
            Player* now = valid_players[i];
        }
    }
}


void showRank() {
    //判断总筹码数量
    //比较大小
    //输出最终结果
}