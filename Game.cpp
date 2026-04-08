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
    
}

void Game::bettingRound(){

}

int Game::settleRound