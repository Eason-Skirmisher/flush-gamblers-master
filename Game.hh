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
    std::vector<Player> original_players;  // 保存初始玩家状态
    std::vector<Player> game_players;      // 当前大局的玩家
    Deck game_deck;
    int session_count = 0;                 // 当前大局数（1-3）
    int pot = 0;
    
    const int TOTAL_SESSIONS = 3;          // 总共3大局
    const int ROUNDS_PER_SESSION = 3;      // 每大局3小局
    
    void init_player();
    void resetForNewSession();              // 重置玩家状态（恢复筹码）
    void playSession();                     // 进行一大局（3小局）
    void playRound();                       // 进行一小局
    void bettingRound(int& current_bet, int max_rounds);
    void ultimateShowdown();
    void showSessionRanking() const;        // 每大局结束显示排名
    void showFinalRanking() const;          // 最终排名
    void removeBrokePlayers();
    void savePlayerStates();                // 保存初始状态
    void restorePlayerStates();             // 恢复初始状态（新大局开始时）
};