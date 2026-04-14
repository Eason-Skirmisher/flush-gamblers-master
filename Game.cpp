// Game.cpp
#include "Game.hh"
#include "handhelper.hh" 
#include "Rule.hh"
#include "UI.hh"
#include <iostream>
#include <algorithm>
#include <limits>

Game::Game() {
    init_player();
    savePlayerStates();  // 保存初始状态
    pot = 0;
}

void Game::init_player() {
    game_players.clear();
    game_players.emplace_back(0, "Akali", 2000);
    game_players.emplace_back(1, "Jesko", 2000);
    game_players.emplace_back(2, "Nancy", 2000);
    game_players.emplace_back(3, "Eason", 2000);
    game_players.emplace_back(4, "Kristenpire", 2000);
}

void Game::savePlayerStates() {
    original_players = game_players;  // 深拷贝保存初始状态
}

void Game::resetForNewSession() {
    // ⚠️ 删除或注释掉这行 - 不再恢复筹码
    // game_players = original_players;
    
    // 只重置本轮状态，不清空筹码
    for (auto& p : game_players) {
        p.resetRoundState();  // 重置弃牌状态、下注额等，但筹码不变
        clear(p.hand);       // 清空手牌
    }
}

void Game::run() {
    UI::showWelcome();
    
    int choice = UI::showMainMenu();
    if (choice == 2) {
        std::cout << "Exit Game, see you next time!\n";
        return;
    }
    
    // 进行3大局
    for (session_count = 1; session_count <= TOTAL_SESSIONS; ++session_count) {
        UI::clearScreen();
        std::cout << ANSI_YELLOW << "\n========================================" << ANSI_RESET << std::endl;
        std::cout << ANSI_RED << "        SESSION " << session_count << " / " << TOTAL_SESSIONS << ANSI_RESET << std::endl;
        std::cout << ANSI_YELLOW << "========================================" << ANSI_RESET << std::endl;
        
        // 显示当前筹码情况（开局时显示）
        std::cout << "\n" << ANSI_CYAN << "Current chips status:" << ANSI_RESET << std::endl;
        for (const auto& p : game_players) {
            std::cout << "  " << p.name << ": " << p.chips << " chips" << std::endl;
        }
        
        // 只有第一大局不需要重置，第二、三大局只重置状态不恢复筹码
        if (session_count > 1) {
            resetForNewSession();  // 只重置手牌和弃牌状态，筹码继承
        }
        
        // 检查是否有足够玩家
        removeBrokePlayers();
        if (game_players.size() < 2) {
            std::cout << "\n" << ANSI_RED << "Not enough players to continue the tournament!" << ANSI_RESET << std::endl;
            break;
        }
        
        // 进行一大局（包含3小局）
        playSession();
        
        // 每大局结束后显示排名
        showSessionRanking();
        
        // 如果不是最后一局，询问是否继续
        if (session_count < TOTAL_SESSIONS) {
            if (!UI::askContinue()) {
                std::cout << "Game interrupted. Final ranking:\n";
                break;
            }
        }
    }
    
    // 显示最终排名
    showFinalRanking();
}

void Game::playSession() {
    // 进行3小局
    for (int round = 1; round <= ROUNDS_PER_SESSION; ++round) {
        UI::clearScreen();
        std::cout << "\n" << ANSI_CYAN << "=== Session " << session_count 
                  << " - Round " << round << " / " << ROUNDS_PER_SESSION << " ===\n" << ANSI_RESET << std::endl;
        
        // 移除破产玩家
        removeBrokePlayers();
        
        if (game_players.size() < 2) {
            std::cout << ANSI_RED << "Not enough players to continue this session.\n" << ANSI_RESET << std::endl;
            break;
        }
        
        // 进行一小局
        playRound();
        
        // 询问是否继续下一小局
        if (round < ROUNDS_PER_SESSION) {
            if (!UI::askContinue()) {
                std::cout << "Session interrupted.\n";
                break;
            }
        }
    }
}

void Game::playRound() {
    // 重置本轮状态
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
        p.is_lookcard = true;
    }
    
    // 底注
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
            std::cout << p.name << " doesn't have enough chips for ante! (" << p.chips << " chips)\n";
            p.is_folded = true;
        }
    }
    
    // 三回合行动
    bettingRound(current_bet, 3);
    
    // 检查剩余玩家并结算
    std::vector<Player*> active;
    for (auto& p : game_players) {
        if (!p.is_folded && p.chips > 0) active.push_back(&p);
    }
    
    if (active.size() == 1) {
        active[0]->chips += pot;
        std::cout << "\n>>> " << active[0]->name << " wins the pot of " << pot << " chips!\n";
        UI::showShowdown(game_players.data(), active[0]->id, pot);
        pot = 0;
    } else if (active.size() > 1) {
        ultimateShowdown();
    }
}

void Game::bettingRound(int& current_bet, int max_rounds) {
    std::cout << "\n=== " << max_rounds << "-Round Betting Phase ===\n";
    
    std::vector<Player*> active_players;
    for (auto& p : game_players) {
        if (!p.is_folded && p.chips > 0) active_players.push_back(&p);
    }
    
    for (int round = 0; round < max_rounds; ++round) {
        if (active_players.size() <= 1) break;
        
        std::cout << "\n--- Round " << (round + 1) << " of " << max_rounds << " ---\n";
        
        std::vector<Player*> round_players = active_players;
        for (Player* now : round_players) {
            if (now->is_folded) continue;
            if (now->chips == 0 && now->current_bet == current_bet) continue;
            
            UI::displayTable(game_players, now->id, pot, round + 1);
            UI::displayHandSelf(now->hand, now->is_lookcard);
            
            for (Player* other : active_players) {
                if (other != now) {
                    UI::displayHandOpponent(other->id, other->is_folded);
                }
            }
            
            int to_call = current_bet - now->current_bet;
            if (to_call < 0) to_call = 0;
            int min_bet = (to_call > 0) ? to_call : 100;
            
            int action = UI::getPlayerAction(now->id, min_bet, now->chips);
            
            if (action == 1) {  // 弃牌
                now->is_folded = true;
                std::cout << now->name << " folds.\n";
                active_players.erase(std::remove(active_players.begin(), active_players.end(), now), active_players.end());
                if (active_players.size() <= 1) break;
                continue;
            }
            else if (action == 2) {  // 跟注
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
            else if (action == 3) {  // 加注
                if (now->bet_times >= 1) {
                    std::cout << "You can only raise once per round!\n";
                    continue;
                }
                
                // 计算上次的加注金额（当前总下注额 - 初始底注100）
                int last_raise = current_bet - 100;
                if (last_raise < 0) last_raise = 0;
                
                // 最小加注金额：初始100，之后每次是上次加注额+10
                int min_raise_amount;
                if (last_raise == 0) {
                    min_raise_amount = 100;  // 第一次加注最小100
                } else {
                    min_raise_amount = last_raise + 10;  // 后续加注：上次加注额+10
                }
                
                // 加注后的总下注额
                int min_total_bet = now->current_bet + min_raise_amount;
                int max_total_bet = now->chips + now->current_bet;
                
                if (max_total_bet < min_total_bet) {
                    std::cout << "Not enough chips to raise!\n";
                    continue;
                }
                
                std::cout << "\n=== RAISE INFORMATION ===" << std::endl;
                std::cout << "Last raise amount: " << last_raise << " chips" << std::endl;
                std::cout << "Minimum raise amount: " << min_raise_amount << " chips" << std::endl;
                std::cout << "Your chips: " << now->chips << " chips" << std::endl;
                std::cout << "=========================" << std::endl;
                
                int raise = UI::getRaiseAmount(min_raise_amount, now->chips);
                
                now->chips -= raise;
                pot += raise;
                now->current_bet += raise;
                now->bet_times++;
                current_bet = now->current_bet;
                
                std::cout << now->name << " raises by " << raise 
                        << " chips (total bet: " << current_bet << ")\n";
            }
            else if (action == 4) {  // 比牌
                std::vector<Player*> opponents;
                for (Player* p : active_players) {
                    if (p != now && !p->is_folded) opponents.push_back(p);
                }
                if (opponents.empty()) {
                    std::cout << "No other players to challenge!\n";
                    continue;
                }
                
                std::cout << "\n========== CHALLENGE OPPONENT ==========\n";
                std::cout << "Remaining players:\n";
                for (size_t i = 0; i < opponents.size(); ++i) {
                    std::cout << "  " << (i + 1) << ". " << opponents[i]->name << "\n";
                }
                std::cout << "Enter the number to challenge: ";
                
                int choice;
                std::cin >> choice;
                if (std::cin.fail() || choice < 1 || choice > (int)opponents.size()) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Invalid input! Challenge cancelled.\n";
                    continue;
                }
                
                Player* target = opponents[choice - 1];
                
                std::vector<Card> handNow, handTarget;
                for (int i = 0; i < now->hand.size(); ++i) handNow.push_back(getCard(now->hand, i));
                for (int i = 0; i < target->hand.size(); ++i) handTarget.push_back(getCard(target->hand, i));
                
                HandResult resNow = Rule::evaluateHand(handNow);
                HandResult resTarget = Rule::evaluateHand(handTarget);
                
                if (resNow.points > resTarget.points) {
                    target->is_folded = true;
                    std::cout << now->name << " wins! " << target->name << " is out.\n";
                    active_players.erase(std::remove(active_players.begin(), active_players.end(), target), active_players.end());
                } else {
                    now->is_folded = true;
                    std::cout << target->name << " wins! " << now->name << " is out.\n";
                    active_players.erase(std::remove(active_players.begin(), active_players.end(), now), active_players.end());
                    break;
                }
                if (active_players.size() <= 1) break;
            }
            
            if (active_players.size() <= 1) break;
        }
        
        if (active_players.size() <= 1) break;
    }
    
    std::cout << "\n=== Betting Phase End ===\n";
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
    
    std::vector<int> active_ids;
    for (Player* p : active) active_ids.push_back(p->id);
    
    int winner_id = Rule::comparePlayers(game_players.data(), active_ids);
    Player* winner = &game_players[winner_id];
    winner->chips += pot;
    
    UI::showShowdown(game_players.data(), winner_id, pot);
    pot = 0;
}

void Game::showSessionRanking() const {
    std::cout << "\n" << ANSI_YELLOW << "========================================" << ANSI_RESET << std::endl;
    std::cout << ANSI_GREEN << "     SESSION " << session_count << " FINAL RANKING" << ANSI_RESET << std::endl;
    std::cout << ANSI_YELLOW << "========================================" << ANSI_RESET << std::endl;
    
    std::vector<Player> sorted = game_players;
    std::sort(sorted.begin(), sorted.end(),
              [](const Player& a, const Player& b) { return a.chips > b.chips; });
    
    for (size_t i = 0; i < sorted.size(); ++i) {
        // 计算与初始筹码的差值
        int initial_chips = 2000;  // 初始筹码
        int chips_change = sorted[i].chips - initial_chips;
        
        std::cout << (i + 1) << ". " << sorted[i].name;
        std::cout << " - " << sorted[i].chips << " chips";
        if (chips_change > 0) {
            std::cout << ANSI_GREEN << " (+" << chips_change << ")" << ANSI_RESET;
        } else if (chips_change < 0) {
            std::cout << ANSI_RED << " (" << chips_change << ")" << ANSI_RESET;
        }
        std::cout << std::endl;
    }
    std::cout << ANSI_YELLOW << "========================================\n" << ANSI_RESET << std::endl;
}

void Game::showFinalRanking() const {
    std::cout << "\n" << ANSI_MAGENTA << "╔════════════════════════════════════════╗" << ANSI_RESET << std::endl;
    std::cout << ANSI_MAGENTA << "║        FINAL TOURNAMENT RANKING        ║" << ANSI_RESET << std::endl;
    std::cout << ANSI_MAGENTA << "╚════════════════════════════════════════╝" << ANSI_RESET << std::endl;
    
    std::vector<Player> sorted = game_players;
    std::sort(sorted.begin(), sorted.end(),
              [](const Player& a, const Player& b) { return a.chips > b.chips; });
    
    for (size_t i = 0; i < sorted.size(); ++i) {
        std::cout << ANSI_YELLOW << "  " << (i + 1) << ". " << ANSI_RESET;
        if (i == 0) std::cout << ANSI_GREEN << "🏆 ";
        std::cout << sorted[i].name << ANSI_RESET;
        std::cout << " - " << ANSI_CYAN << sorted[i].chips << " chips" << ANSI_RESET;
        
        int total_change = sorted[i].chips - 2000;
        if (total_change > 0) {
            std::cout << ANSI_GREEN << " (+" << total_change << ")" << ANSI_RESET;
        } else if (total_change < 0) {
            std::cout << ANSI_RED << " (" << total_change << ")" << ANSI_RESET;
        }
        std::cout << std::endl;
    }
    std::cout << ANSI_MAGENTA << "========================================\n" << ANSI_RESET << std::endl;
}

void Game::removeBrokePlayers() {
    game_players.erase(
        std::remove_if(game_players.begin(), game_players.end(),
        [](const Player& p) { return p.chips <= 0; }),
        game_players.end()
    );
}