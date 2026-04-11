#include "Game.hh"
#include "rule.hh"
#include "ui.hh"
#include <iostream>
#include <algorithm>
//???
#include <limits>
//这个呢？？
UI ui;

Game::Game() {
    init_player();
    round_count = 0;
    pot = 0;
}

void Game::init_player() {
    //为啥要clear，刚创建 里面不是控的吗
    game_players.clear();
    //push_back手动，emplace_back自动，创建+放入   都为末尾
    game_players.emplace_back(0, "Akali", 2000);
    game_players.emplace_back(1, "Jesko", 2000);
    game_players.emplace_back(2, "Nancy", 2000);
    game_players.emplace_back(3, "Eason", 2000);
}

//?????
void Game::removeBrokePlayers() {
    game_players.erase(
        std::remove_if(game_players.begin(),game_players.end(),
        [](const Player& P) { return P.chips <= 100; }),
        game_players.end()
    );
}

void Game::run() {
    UI::showWelcome();


    while (round_count < TOTAL_ROUNDS) {
        UI::clearScreen();
        int choice = UI::showMainMenu();
        if (choice == 2) {
            std::cout << "Exit Game, see you next time!\n";
            break;
        }

        removeBrokePlayers();
        //人不够，不应该直接宣告胜利吗？
        if (game_players.size() < 2) {
            std::cout << "Not enough players to continue. Game over.\n";
            break;
        }

        //以下未看
        std::cout << "\n===== Round " << (round_count + 1) << " / " << TOTAL_ROUNDS << " =====\n";
        playRound();
        round_count++;

        if (round_count >= TOTAL_ROUNDS) {
            std::cout << "\nAll " << TOTAL_ROUNDS << " rounds completed!\n";
            break;
        }

        if (!UI::askContinue()) {
            std::cout << "Game interrupted. Final ranking:\n";
            break;
        }
    }

    showRanking();
}

void Game::playRound() {
    for (auto& P : game_players) {
        //忘记了在哪里
        P.resetRoundState();
    }
    //??? // 准备牌堆并发牌
    game_deck.reset();
    game_deck.shuffle();

    //发牌函数，暂定，虚jesko修改
    for (auto& p : game_players) {
        for (int i = 0; i < CARDS_PER_HAND; ++i) {
            p.hand.addCard(game_deck.draw());
        }
    }

    pot = 0;
    int current_bet = 100;

    //初始下底注阶段
    std::cout << "\n=== Ante Phase ===\n";
    for (auto& P : game_players) {
        if (P.chips >= current_bet) {
            P.chips -= current_bet;
            pot += current_bet;
            //???
            P.current_bet = current_bet;
            std::cout << P.name << " posts ante " << current_bet << "\n";
        }
    }

    //so short??
    bettingRound(current_bet);

    settleRound();
}

void Game::bettingRound(int& current_bet) {
    std::cout << "\n=== Betting Round ===\n";
    
    std::vector<Player*> active_players;
    //------------------------------------------------------------------------
    for (auto& P : game_players) {
        //？push  back
        if (!P.is_folded) active_players.push_back(&P);
    }

    bool betting_done = false;
    while (!betting_done) {
        betting_done = true;
        
        for (auto it = active_players.begin(); it != active_players.end(); ) {
            Player* now = *it;
        
        if (now->is_folded) { ++it; continue; }
        if (now->chips == 0 && now->current_bet == current_bet) { ++it; continue; }

        //？？？
        UI::displayTable(game_players.data(), now->id, pot, round_count + 1);
        UI::displayHandSelf(now->hand, now->is_lookcard);

        for (Player* other : active_players) {
                if (other != now) {
                    UI::displayHandOpponent(other->id, other->is_folded);
                }
            }

            int to_call = current_bet - now->current_bet;
            if (to_call < 0) to_call = 0;

            int min_bet = (to_call > 0) ? to_call : MIN_BET;
            int action = UI::getPlayerAction(now->id, min_bet, now->chips);  // 现在返回1-4
//---------------------------------------------------------------------------
        //弃牌
        if (action == 1) {
            now->is_folded = true;
                std::cout << now->name << " folds.\n";
                it = active_players.erase(it);
                continue;
        }
        
        //跟注
        else if (action == 2) {
            if (to_call > 0) {
                //有钱跟注的情况
                if (now->chips >= to_call) {
                    now->chips -= to_call;
                    pot += to_call;
                    now->current_bet = current_bet;
                    std::cout << now->name << " calls " << to_call << "\n";
                } 
                //添加一个功能吧，没钱了自动allin 然后选择一个对象选择4
                else {
                    pot += now->chips;
                    now->current_bet += now->chips;
                    now->chips = 0;
                    std::cout << now->name << " goes all-in!\n";
                }
            } 
            //跟注过，无法再次跟注
            else {
                std::cout << now->name << " checks.\n";
            }
            ++it;
        }
        //加注
        else if (action == 3) { 
            if (now->bet_times >= 1) {
                std::cout << "You can only bet once per round!\n";
                continue;
            }
            int min_raise = current_bet + 10;
            int max_raise = now->chips;
            //筹码小于最小加注金额
            if (max_raise < min_raise) {
                std::cout << "Not enough chips to raise!\n";
                continue;
            }
            int raise = UI::getRaiseAmount(min_raise, max_raise);
            now->chips -= raise;
            pot += raise;
            now->current_bet += raise;
            now->bet_times++;
            current_bet = now->current_bet;
            betting_done = false;
            std::cout << now->name << " raises to " << current_bet << "\n";
            ++it;
        }
        //比牌
        else if (action == 4) {
            std::cout << "Enter opponent ID to challenge: ";
            int target_id;
            std::cin >> target_id;
            //？
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            target_id -= 1;
            Player* target = nullptr;
            for (Player* p : active_players) {
                if (p->id == target_id && p != now && !p->is_folded) {
                    target = p;
                    break;
                }
            }

            if (!target) {
                std::cout << "Invalid target! Please choose again.\n";
                continue; 
            }

            //------------------------------------
            std::vector<Card> handNow, handTarget;
            for (int i = 0; i < now->hand.size(); ++i) handNow.push_back(now->hand.getCard(i));
            for (int i = 0; i < target->hand.size(); ++i) handTarget.push_back(target->hand.getCard(i));
            
            HandResult resNow = Rule::evaluateHand(handNow);
            HandResult resTarget = Rule::evaluateHand(handTarget);

            int result = 0;
            if (resNow.points > resTarget.points)
                result = 1;      // now 赢
            else if (resNow.points < resTarget.points)
                result = -1;     // target 赢
            else
                result = 0;      // 平局（极少见）
            //------------------------------------------
            if (result > 0) {
                target->is_folded = true;
                std::cout << now->name << " wins the challenge! " << target->name << " is out.\n";
                for (auto iter = active_players.begin(); iter != active_players.end(); ++iter) {
                    if (*iter == target) {
                        active_players.erase(iter);
                        break;
                    }
                }
            } 
            else {
                //自己输掉的情况
                now->is_folded = true;
                std::cout << target->name << " wins the challenge! " << now->name << " is out.\n";
                it = active_players.erase(it);
                continue;
            }
            ++it;
        }

            // 检查是否只剩一人
            if (active_players.size() <= 1) {
                betting_done = true;
                break;
            }

            // 检查是否所有人都已跟平或全下
            bool all_settled = true;
            for (Player* p : active_players) {
                if (!p->is_folded && p->chips > 0 && p->current_bet < current_bet) {
                    all_settled = false;
                    break;
                }
            }
            if (all_settled) betting_done = true;
        }
    }
}
//------------------------------------
int Game::settleRound() {
    //创建的新类别，未弃牌人，即有效玩家
    std::vector<Player*> valid_players;
    for (Player& P : game_players) {
        //筛选是否弃牌
        if (!P.is_folded) {
            //未弃牌的设置为有效玩家
            valid_players.push_back(&P);
        }
    }

    if (valid_players.empty()) {
        std::cout << "No active players left. Pot remains.\n";
        pot = 0;
        return -1;   // 没有赢家，返回 -1 表示异常
    }
    //还要吗
    //Rule rule;
    //bet为上一次的底注，每一次加价必须高于底注
    //int last_bet = 100;

    Player* winner = nullptr;

    if(valid_players.size() == 1) {
        winner = valid_players[0];
    }
    //未看---------------
    else {
        std::vector<int> active_ids;
        for (Player* p : valid_players) active_ids.push_back(p->id);
        int winner_id = Rule::comparePlayers(game_players.data(), active_ids);
        winner = &game_players[winner_id];
    }

    winner->chips += pot;
    std::cout << "\n>>> " << winner->name << " wins the pot of " << pot << " chips!\n";

    UI::showShowdown(game_players.data(), winner->id, pot);

    pot = 0;
    return winner->id;   // 返回赢家id

}

//未看------------------------
void Game::showRanking() const {
    std::cout << "\n========== Final Ranking ==========\n";
    std::vector<Player> sorted = game_players;
    std::sort(sorted.begin(), sorted.end(),
              [](const Player& a, const Player& b) { return a.chips > b.chips; });

    for (size_t i = 0; i < sorted.size(); ++i) {
        std::cout << i + 1 << ". " << sorted[i].name
                  << " - " << sorted[i].chips << " chips\n";
    }
    std::cout << "===================================\n";
}