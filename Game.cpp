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
    Rule rule;
    //bet为上一次的底注，每一次加价必须高于底注
    int last_bet = 100;
    while(valid_players.size() > 1) {
        for (int i = 0; i < valid_players.size();i++) {
            Player* now = valid_players[i];
            std::cout << "\nIt's " << now->name << "'s turn : Choose 1.add bet 2.look card 3.give up 4.compare | current pot: " << pot << ". current bet: " << bet << "\n";
            int choice;
            std::cin >> choice;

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
    }


void showRank() {
    //判断总筹码数量
    //比较大小
    //输出最终结果
}