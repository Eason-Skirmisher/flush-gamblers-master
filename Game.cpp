#include "Game.hh"
#include "Rule.hh"
#include "UI.hh"
#include <iostream>
#include <algorithm>
//???
#include <limits>
//这个呢？？
UI ui;

Game::Game() {
    init_player();
    pot = 0;
}

void Game::init_player() {
    game_players.clear();
    game_players.emplace_back(0, "Akali", 2000);
    game_players.emplace_back(1, "Jesko", 2000);
    game_players.emplace_back(2, "Nancy", 2000);
    game_players.emplace_back(3, "Eason", 2000);
    game_players.emplace_back(4, "Kristenpire", 2000);  // 新增玩家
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
    int choice = UI::showMainMenu();
    if (choice == 2) {
        std::cout << "Exit Game, see you next time!\n";
        return;
    }

    UI::clearScreen();
    removeBrokePlayers();
    if (game_players.size() < 2) {
        std::cout << "Not enough players to continue. Game over.\n";
        return;
    }

    playRound();          // 单局完整游戏（发牌 + 三轮行动 + 结算）
    showRanking();
}


void Game::playRound() {
    // 重置所有玩家状态
    for (auto& p : game_players) {
        p.resetRoundState();
    }

    // 发牌
    game_deck.reset();
    game_deck.shuffle();
    for (auto& p : game_players) {
        for (int i = 0; i < CARDS_PER_HAND; ++i) {
            p.hand.addCard(game_deck.draw());
        }
        p.is_lookcard = true;   // 默认看牌
    }

    // 底注（每人100）
    pot = 0;
    int current_bet = 100;
    std::cout << "\n=== Ante Phase ===\n";
    for (auto& p : game_players) {
        if (p.chips >= current_bet) {
            p.chips -= current_bet;
            pot += current_bet;
            p.current_bet = current_bet;
            std::cout << p.name << " posts ante " << current_bet << "\n";
        } else {
            std::cout << p.name << " doesn't have enough chips for ante!\n";
            p.is_folded = true;
        }
    }

    // 三回合行动（每回合所有未弃牌玩家依次行动）
    bettingRound(current_bet, 3);   // 最多3回合

    // 检查剩余玩家数量
    std::vector<Player*> active;
    for (auto& p : game_players) {
        if (!p.is_folded && p.chips > 0) active.push_back(&p);
    }

    if (active.size() == 1) {
        // 只剩一人，直接胜利
        awardPotToWinner(active[0]);
    } else if (active.size() > 1) {
        // 多人存活，强制终极决战
        ultimateShowdown();
    }
}

void Game::bettingRound(int& current_bet, int max_rounds) {
    std::cout << "\n=== " << max_rounds << "-Round Betting Phase ===\n";

    // 活跃玩家列表（指针，便于动态删除）
    std::vector<Player*> active_players;
    for (auto& p : game_players) {
        if (!p.is_folded && p.chips > 0) active_players.push_back(&p);
    }

    for (int round = 0; round < max_rounds; ++round) {
        if (active_players.size() <= 1) break;  // 已决出胜者

        std::cout << "\n--- Round " << (round + 1) << " of " << max_rounds << " ---\n";

        // 每回合按固定顺序行动（原玩家顺序）
        std::vector<Player*> round_players = active_players; // 复制，防止迭代中删除影响遍历
        for (Player* now : round_players) {
            // 跳过已弃牌或已出局的玩家
            if (now->is_folded) continue;
            if (now->chips == 0 && now->current_bet == current_bet) continue;

            // 显示牌桌信息
            UI::displayTable(game_players, now->id, pot, round + 1);
            UI::displayHandSelf(now->hand, now->is_lookcard);

            // 显示其他玩家状态
            for (Player* other : active_players) {
                if (other != now) {
                    UI::displayHandOpponent(other->id, other->is_folded);
                }
            }

            int to_call = current_bet - now->current_bet;
            if (to_call < 0) to_call = 0;
            int min_bet = (to_call > 0) ? to_call : 100;

            int action = UI::getPlayerAction(now->id, min_bet, now->chips);

            // 弃牌
            if (action == 1) {
                now->is_folded = true;
                std::cout << now->name << " folds.\n";
                // 从活跃列表中移除
                active_players.erase(std::remove(active_players.begin(), active_players.end(), now), active_players.end());
                if (active_players.size() <= 1) break;
                continue;
            }
            // 跟注
            else if (action == 2) {
                if (to_call > 0) {
                    if (now->chips >= to_call) {
                        now->chips -= to_call;
                        pot += to_call;
                        now->current_bet = current_bet;
                        std::cout << now->name << " calls " << to_call << "\n";
                    } else {
                        pot += now->chips;
                        now->current_bet += now->chips;
                        now->chips = 0;
                        std::cout << now->name << " goes all-in!\n";
                    }
                } else {
                    std::cout << now->name << " checks.\n";
                }
            }
            // 加注
            else if (action == 3) {
                if (now->bet_times >= 1) {
                    std::cout << "You can only raise once per round!\n";
                    continue;
                }
                int min_raise = current_bet + 10;
                int max_raise = now->chips;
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
                std::cout << now->name << " raises to " << current_bet << "\n";
            }
            // 比牌（增强版：显示列表，序号选择）
            else if (action == 4) {
                // 构建剩余玩家列表（排除自己）
                std::vector<Player*> opponents;
                for (Player* p : active_players) {
                    if (p != now && !p->is_folded) opponents.push_back(p);
                }
                if (opponents.empty()) {
                    std::cout << "No other players to challenge!\n";
                    continue;
                }

                // 显示列表并获取选择
                int target_idx = UI::selectOpponent(now->id, opponents);
                if (target_idx < 0 || target_idx >= (int)opponents.size()) {
                    std::cout << "Invalid selection, challenge cancelled.\n";
                    continue;
                }
                Player* target = opponents[target_idx];

                // 比牌逻辑
                std::vector<Card> handNow, handTarget;
                for (int i = 0; i < now->hand.size(); ++i) handNow.push_back(now->hand.getCard(i));
                for (int i = 0; i < target->hand.size(); ++i) handTarget.push_back(target->hand.getCard(i));

                HandResult resNow = Rule::evaluateHand(handNow);
                HandResult resTarget = Rule::evaluateHand(handTarget);

                int result = 0;
                if (resNow.points > resTarget.points) result = 1;
                else if (resNow.points < resTarget.points) result = -1;

                if (result > 0) {
                    target->is_folded = true;
                    std::cout << now->name << " wins the challenge! " << target->name << " is out.\n";
                    active_players.erase(std::remove(active_players.begin(), active_players.end(), target), active_players.end());
                } else {
                    now->is_folded = true;
                    std::cout << target->name << " wins the challenge! " << now->name << " is out.\n";
                    active_players.erase(std::remove(active_players.begin(), active_players.end(), now), active_players.end());
                    break;  // 当前玩家出局，跳出本轮循环
                }
                if (active_players.size() <= 1) break;
            }
        } // end for each player

        if (active_players.size() <= 1) break;
    } // end for round

    std::cout << "\n=== Betting Phase End ===\n";
}

//------------------------------------
void Game::awardPotToWinner(Player* winner) {
    if (!winner) return;
    winner->chips += pot;
    std::cout << "\n>>> " << winner->name << " wins the pot of " << pot << " chips!\n";
    UI::showShowdown(game_players.data(), winner->id, pot);
    pot = 0;
}

// 2. 多人比牌结算（替代原 settleRound，供 ultimateShowdown 调用）
void Game::showdownAndAward() {
    std::vector<Player*> active_players;
    for (Player& p : game_players) {
        if (!p.is_folded && p.chips > 0) {
            active_players.push_back(&p);
        }
    }
    
    if (active_players.empty()) {
        std::cout << "No active players left. Pot remains.\n";
        pot = 0;
        return;
    }
    
    if (active_players.size() == 1) {
        awardPotToWinner(active_players[0]);
        return;
    }
    
    // 多人比牌
    std::vector<int> active_ids;
    for (Player* p : active_players) {
        active_ids.push_back(p->id);
    }
    
    int winner_id = Rule::comparePlayers(game_players.data(), active_ids);
    Player* winner = &game_players[winner_id];
    awardPotToWinner(winner);
}

void Game::ultimateShowdown() {
    std::vector<Player*> active;
    for (auto& p : game_players) {
        if (!p.is_folded && p.chips > 0) active.push_back(&p);
    }

    if (active.size() <= 1) {
        if (!active.empty()) {
            active[0]->chips += pot;
            UI::showShowdown(game_players.data(), active[0]->id, pot);
        }
        pot = 0;
        return;
    }

    // 收集活跃玩家的ID
    std::vector<int> active_ids;
    for (Player* p : active) active_ids.push_back(p->id);

    // 用规则比较所有存活玩家
    int winner_id = Rule::comparePlayers(game_players.data(), active_ids);
    Player* winner = &game_players[winner_id];
    winner->chips += pot;

    // 调用专门的终极决战UI
    UI::showUltimateShowdown(game_players.data(), active, winner_id, pot);
    pot = 0;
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