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
}

void Game::init_player() {
    //为啥要clear，刚创建 里面不是控的吗
    game_players.clear();
    //push_back手动，emplace_back自动，创建+放入   都为末尾
    game_players.emplace_back(0, "Akali", 10000000000);
    game_players.emplace_back(1, "Jesko", 1000);
    game_players.emplace_back(2, "Nancy", 1000);
    game_players.emplace_back(3, "Eason", 1000);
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
    for (auto& P : game_players) {
        //？
        if (P.is_folded) active_players.push_back(&P);
    }
//------------------------------------------------------------------------------
    bool betting_done = false;
    while (!betting_done) {
        betting_done = true;

        //？？？
        UI::displayTable(game_players.data(), P.id, pot);
        UI::displayHandSelf(P.hand, P.is_lookcard);

        int action = UI::getPlayerAction(P.id, current_bet, P.chips);

        switch (action) {
            case 1: { 
                P.is_folded = true;
                std::cout << p.name << " folds.\n";
                break;
            }
            case 2: { // 跟注
                int call_amount = current_bet - p.current_bet;
                if (call_amount > 0) {
                    if (p.chips >= call_amount) {
                        p.chips -= call_amount;
                        pot += call_amount;
                        p.current_bet = current_bet;
                        std::cout << p.name << " calls " << call_amount << "\n";
                    } else {
                        // 筹码不够，全下
                        pot += p.chips;
                        p.current_bet += p.chips;
                        p.chips = 0;
                        std::cout << p.name << " goes all-in!\n";
                    }
                } else {
                    std::cout << p.name << " checks.\n";
                }
                break;
            }
            case 3: { // 加注
                int max_raise = p.chips;
                int raise = UI::getRaiseAmount(current_bet, max_raise);
                p.chips -= raise;
                pot += raise;
                current_bet = raise;
                p.current_bet = raise;
                std::cout << p.name << " raises to " << raise << "\n";
                break;
            }
            default:
                std::cout << "Invalid action, treated as fold.\n";
                p.is_folded = true;
        }
}
int Game::settleRound(Deck& deck) {
    //创建的新类别，未弃牌人，即有效玩家
    std::vector<Player*> valid_players;
    for (Player& P : game_players) {
        //筛选是否弃牌
        if (!P.is_folded) {
            //未弃牌的设置为有效玩家
            valid_players.push_back(&P);
        }
    }
    Rule rule;
    //bet为上一次的底注，每一次加价必须高于底注
    int last_bet = 100;
    while(valid_players.size() > 1) {
        for (int i = 0; i < valid_players.size();i++) {
            Player* now = valid_players[i];
            ui.clearScreen();
            //展示牌桌状态
            ui.displayTable(game_players.data(), now->id, pot);
            //std::cout << "\nIt's " << now->name << "'s turn : Choose 1.add bet 2.look card 3.give up 4.compare | current pot: " << pot << ". current bet: " << bet << "\n";
            //std::cin >> choice;

            //展示自己的手牌
            ui.displayHandSelf(now->hand, now->is_lookcard);

            //展示对手状态？？
            for (Player* P : valid_players) {
                if (P != now) {
                    ui.displayHandOpponent(P->id, P->is_folded);
                }
            }
            //存疑min——bet
            int choice = ui.getPlayerAction(now->id, min_bet, now->chips);

            if (choice == 1) {
                if (now->bet_times >= 1) {
                    std::cout << "You can only bet one time in one turn.";
                    i--;
                    continue;
                }
                std::cout << "Please enter the num you want to add.";
                int add_bet;
                std::cin >> add_bet;
                //下注后玩家状态改变
                now->chips -= add_bet;
                now->bet_times++;
                last_bet = add_bet;
                pot += add_bet;
                std::cout << "Success bet! Current pot: " << pot << "\n";

            }

            else if (choice == 2) {
                now->is_lookcard = true;
                std::cout << "Have looked card, coward!\n";
            }

            else if (choice == 3) {
                now->is_giveup = true;
                valid_players.erase(valid_players.begin() + i);
                i--;
                continue;
            }

            else if (choice == 4) {
                //函数，打印牌桌状态，可用玩家，筹码，是否看牌-0---未补充

                std::cout << "Who do you want to challenge? Enter: ";
                int beat_id;
                std::cin >> beat_id;

                Player* target = nullptr;
                for (Player* P : valid_players) {
                    if (P->id == beat_id) {
                        target = P;
                    }
                }
                // ||是or 的意思 , !target 意思是这个target指针是空的，刚才并没有找到玩家
                if (!target || target == now) {
                    std::cout << "Invalid ID! Please choose your operation again!";
                    i--;
                    continue;
                }

                int result = rule.compareHand(now->hand, target->hand);

                if (result > 0) {
                    target->is_giveup = true;
                    for (int j = 0; j < valid_players.size();j++) {
                        if (valid_players[j] == target) {
                            valid_players.erase(valid_players.begin() + j);
                            break;
                        }
                    }
                    std::cout << now->name << "win over" << target->name << ", " << target->name << "Out!\n";
                }

                else {
                    now->is_giveup = true;
                    valid_players.erase(valid_players.begin() + i);
                    i--;
                    std::cout << target->name << "win over" << now->name << ", " << now->name << "Out!\n";
                    }
                }
            }
        }

        Player* winner = valid_players[0];
        winner->chips += pot;
        std::cout << "This round is ovber. The winner is " << winner->name << " He get the " << pot << "$";
        pot = 0;
        return winner->id;
    }


void showRank() {
    //判断总筹码数量
    //比较大小
    //输出最终结果
}