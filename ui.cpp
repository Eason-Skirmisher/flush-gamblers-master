#include "UI.hh"
#include "Card.hh"
#include "Player.hh"
#include <iostream>
#include <vector>
#include <limits> // 用于输入流缓冲区清空
#include <sstream>
using namespace std;

void UI::clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}


std::string getCardSymbols(const Card& card, std::string& suit, std::string& rank) {
    std::stringstream ss;
    ss << card;
    std::string card_str = ss.str();
    
    // card_str 格式如："♥A", "♠10", "♦K" 等
    if (card_str.length() >= 2) {
        suit = card_str.substr(0, 1);  // 花色符号
        rank = card_str.substr(1);      // 点数符号
    }
    return card_str;
}


// 显示欢迎界面（修复：增加按键阻塞，避免直接跳过）
void UI::showWelcome() {
    cout << ANSI_CYAN;
    cout << R"( ______  _      _    _   _____  _    _           _____            __  __  ____   _       ______  _____    _____)" << endl;
    cout << ANSI_MAGENTA;
    cout << R"(|  ____|| |    | |  | | / ____|| |  | |         / ____|    /\    |  \/  ||  _ \ | |     |  ____||  __ \  / ____|)" << endl;
    cout << ANSI_CYAN;
    cout << R"(| |__   | |    | |  | || (___  | |__| | ______ | |  __    /  \   | \  / || |_) || |     | |__   | |__) || (___  )" << endl;
    cout << ANSI_MAGENTA;
    cout << R"(|  __|  | |    | |  | | \___ \ |  __  ||______|| | |_ |  / /\ \  | |\/| ||  _ < | |     |  __|  |  _  /  \___ \ )" << endl;
    cout << ANSI_CYAN;
    cout << R"(| |     | |____| |__| | ____) || |  | |        | |__| | / ____ \ | |  | || |_) || |____ | |____ | | \ \  ____) |)" << endl;
    cout << ANSI_MAGENTA;
    cout << R"(|_|     |______|\____/ |_____/ |_|  |_|         \_____|/_/    \_\|_|  |_||____/ |______||______||_|  \_\|_____/ )" << endl;
    cout << ANSI_WHITE;
    cout << R"(                                          
                __        
 _      _____  / /________  ____ ___  ___ 
| | /| / / _ \/ / ___/ __ \/ __ `__ \/ _ \
| |/ |/ /  __/ / /__/ /_/ / / / / / /  __/
|__/|__/\___/_/\___/\____/_/ /_/ /_/\___/ 
                                          )" << endl;
    cout << ANSI_RESET << endl;

    cout << "Press any key to enter the game..." << endl;
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // 清空缓冲区
    cin.get(); // 阻塞等待按键
}

// 显示主菜单（纯白色，风格统一）
int UI::showMainMenu() {
    cout << "==========================================" << endl;
    cout << "             MAIN MENU                     " << endl;
    cout << "==========================================" << endl;
    cout << "             [1] Play" << endl;
    cout << "             [2] Exit" << endl;
    cout << "==========================================" << endl;
    cout << "\nPlease select your choice: ";

    int choice;
    // 鲁棒性优化：处理非数字输入
    while (!(cin >> choice) || choice < 1 || choice > 2) {
        cin.clear(); // 清除输入错误状态
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // 清空缓冲区
        cout << " Invalid input! Enter 1 or 2: ";
    }
    return choice;
}

// 显示牌桌状态（扩展pot参数，颜色区分关键信息）
void UI::displayTable(const std::vector<Player>& players, int current_player_id, int pot, int round_number) {
    clearScreen();

    cout << ANSI_YELLOW << "\n================================================" << ANSI_RESET << endl;
    cout << "        POKER TABLE | TOTAL POT: " << ANSI_GREEN << pot << " CHIPS" << ANSI_RESET << endl;
    cout << "        ROUND: " << ANSI_BLUE << round_number << ANSI_RESET << endl; // 添加回合数显示
    cout << ANSI_YELLOW << "================================================" << ANSI_RESET << endl;

    for (size_t i = 0; i < players.size(); i++) { 
        // 使用玩家的id属性作为编号，而不是循环变量i
        cout << "PLAYER " << players[i].id + 1 << " | " << ANSI_CYAN << players[i].name << ANSI_RESET;

        // 使用玩家的id属性来判断是否是当前回合的玩家
        if (players[i].id == current_player_id) {
            cout << ANSI_BLUE << " (CURRENT TURN ⚡)" << ANSI_RESET;
        }
        if (players[i].is_folded) {
            cout << ANSI_GRAY << " (FOLDED ❌)" << ANSI_RESET;
        }

        cout << "\nCHIPS: " << ANSI_GREEN << players[i].chips << ANSI_RESET << "\n" << endl;
    }

    cout << ANSI_YELLOW << "================================================" << ANSI_RESET << endl;
}

// 显示自己的手牌（复用CARDS_PER_HAND常量，纯白色，排版美观）
//void UI::displayHandSelf(const Card hand[], bool show_all) {
//更改
void UI::displayHandSelf(const Hand& hand, bool show_all) {
    vector<string> lines(7, "");
    
    cout << "\n==========================================\n";
    cout << "              YOUR HAND\n";
    cout << "==========================================\n";
    
    for (int i = 0; i < hand.size(); i++) {
        const Card& card = hand.getCard(i);
        if (show_all) {
            // 使用 stringstream 获取牌的显示
            const Card& card = hand.getCard(i);
            string r = getRank(card.getRank());
            string s = getSuitString(card.getSuit());
            
            lines[0] += "┌─────────┐ ";
            lines[1] += (r == "10") ? "│ 10      │ " : "│ " + r + "       │ ";
            lines[2] += "│         │ ";
            lines[3] += "│    " + s + "    │ ";
            lines[4] += "│         │ ";
            lines[5] += (r == "10") ? "│      10 │ " : "│       " + r + " │ ";
            lines[6] += "└─────────┘ ";
        } else {
            // 牌背面
            lines[0] += "┌─────────┐ ";
            lines[1] += "│ ░░░░░░░ │ ";
            lines[2] += "│ ░░░░░░░ │ ";
            lines[3] += "│ ░░░░░░░ │ ";
            lines[4] += "│ ░░░░░░░ │ ";
            lines[5] += "│ ░░░░░░░ │ ";
            lines[6] += "└─────────┘ ";
        }
    }
    
    for (const auto& line : lines) {
        cout << line << "\n";
    }
    cout << "==========================================\n\n";
}



// 显示对手状态（仅显示弃牌/未弃牌，不显示牌面，风格统一）
void UI::displayHandOpponent(int player_id, bool folded) {
    cout << "Player " << player_id + 1 << ":\n";

    if (folded) {
        cout << ANSI_RED << "❌ Folded" << ANSI_RESET << endl;
    } else {
        // 显示3张背面朝上的牌
        vector<string> lines(7, "");
        for (int i = 0; i < CARDS_PER_HAND; i++) { // 复用CARDS_PER_HAND常量
            lines[0] += "┌─────────┐ ";
            lines[1] += "│ ░░░░░░░ │ ";
            lines[2] += "│ ░░░░░░░ │ ";
            lines[3] += "│ ░░░░░░░ │ ";
            lines[4] += "│ ░░░░░░░ │ ";
            lines[5] += "│ ░░░░░░░ │ ";
            lines[6] += "└─────────┘ ";
        }
        for (const auto& line : lines) {
            cout << line << endl;
        }
    }
    cout << endl;
}

// 获取玩家操作（鲁棒性优化，处理非数字输入，纯白色）
int UI::getPlayerAction(int player_id, int min_bet, int player_chips) {
    int action;

    cout << "\n==========================================" << endl;
    cout << "          PLAYER " << player_id + 1 << " TURN" << endl;
    cout << "==========================================" << endl;
    cout << " Min Bet:    " << min_bet << " chips" << endl;
    cout << " Your Chips: " << player_chips << " chips" << endl;
    cout << "==========================================" << endl;
    cout << " 1. Fold" << endl;
    cout << " 2. Call (" << min_bet << " chips)" << endl;
    cout << " 3. Raise" << endl;
    cout << " 4. Showdown" << endl;
    cout << "==========================================" << endl;
    cout << " Choose action: ";

    // 鲁棒性优化：处理非数字+范围错误输入
    while (!(cin >> action) || action < 1 || action > 4) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << " Invalid input! Enter 1-4: ";
    }
    return action;
}

// 获取加注金额（鲁棒性优化，处理非数字+范围错误输入）
int UI::getRaiseAmount(int min_raise, int max_raise) {
    int amount;

    cout << "\n==========================================" << endl;
    cout << "              RAISE AMOUNT" << endl;
    cout << "==========================================" << endl;
    cout << " Range: " << min_raise << " ~ " << max_raise << " chips" << endl;
    cout << " Enter amount: ";

    // 鲁棒性优化：处理非数字+范围错误输入
    while (!(cin >> amount) || amount < min_raise || amount > max_raise) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << " Invalid! Enter " << min_raise << "-" << max_raise << ": ";
    }
    return amount;
}

// 询问是否继续游戏（补充声明，鲁棒性优化，处理非y/n输入）
bool UI::askContinue() {
    char choice;

    cout << "\n==========================================" << endl;
    cout << "          CONTINUE THE GAME?" << endl;
    cout << "==========================================" << endl;
    cout << " Continue? (y/n): ";

    // 鲁棒性优化：处理非y/n输入
    while (!(cin >> choice) || (choice != 'y' && choice != 'Y' && choice != 'n' && choice != 'N')) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << " Invalid input! Enter y/n: ";
    }
    return (choice == 'y' || choice == 'Y');
}

// 开牌阶段显示所有人牌面（扩展pot参数，纯白色，排版美观）
//void UI::showShowdown(const Player players[], int winner_id, int pot) { 更改了！！！
void UI::showShowdown(const Player players[], int winner_id, int pot) {
    clearScreen();
    
    cout << "\n==========================================\n";
    cout << "               SHOWDOWN\n";
    cout << "==========================================\n";
    cout << " Pot: " << pot << " chips\n";
    cout << "==========================================\n\n";
    
    // 存储已显示的玩家ID，避免重复显示
    bool displayed_players[TOTAL_PLAYERS] = {false};
    
    // 显示所有玩家的手牌
    for (int i = 0; i < TOTAL_PLAYERS; i++) {
        // 检查玩家是否有效（ID在有效范围内）
        if (players[i].id >= 0 && players[i].id < TOTAL_PLAYERS && !displayed_players[players[i].id]) {
            displayed_players[players[i].id] = true;
            
            cout << "PLAYER " << players[i].id + 1 << " (" << players[i].name << ")\n";
            
            if (players[i].is_folded) {
                cout << "        (FOLDED)\n\n";
            } else {
                vector<string> lines(7, "");
                const Hand& hand = players[i].hand;
                for (int j = 0; j < hand.size(); j++) {
                    const Card& card = hand.getCard(j);
                    
                    std::string rank_str = getRank(card.getRank());
                    std::string suit_str = getSuitString(card.getSuit());
                    
                    lines[0] += "┌─────────┐ ";
                    lines[1] += (rank_str == "10") ? "│ 10      │ " : "│ " + rank_str + "       │ ";
                    lines[2] += "│         │ ";
                    lines[3] += "│    " + suit_str + "    │ ";
                    lines[4] += "│         │ ";
                    lines[5] += (rank_str == "10") ? "│      10 │ " : "│       " + rank_str + " │ ";
                    lines[6] += "└─────────┘ ";
                }
                for (const auto& line : lines) {
                    cout << "        " << line << "\n";
                }
                cout << "\n";
            }
        }
    }
    
    // 找到获胜者
    int winner_index = -1;
    for (int i = 0; i < TOTAL_PLAYERS; i++) {
        if (players[i].id == winner_id) {
            winner_index = i;
            break;
        }
    }
    
    // 显示获胜者信息
    if (winner_index != -1) {
        cout << "==========================================\n";
        cout << ANSI_GREEN << " WINNER: PLAYER " << players[winner_index].id + 1 << " (" << players[winner_index].name << ")\n" << ANSI_RESET;
        cout << ANSI_GREEN << " WINS " << pot << " CHIPS!\n" << ANSI_RESET;
        cout << "==========================================\n\n";
    }
}

// 显示单局结果（颜色区分胜负，阻塞等待按键）
void UI::showResult(int player_id, int chips_won) {
    cout << "\n==========================================\n";
    cout << "               ROUND RESULT\n";
    cout << "==========================================\n";

    if (chips_won > 0) {
        cout << ANSI_GREEN << " PLAYER " << player_id + 1 << " WON " << chips_won << " CHIPS!\n" << ANSI_RESET;
    } else if (chips_won < 0) {
        cout << ANSI_RED << " PLAYER " << player_id + 1 << " LOST " << -chips_won << " CHIPS.\n" << ANSI_RESET;
    } else {
        cout << " PLAYER " << player_id + 1 << " BROKE EVEN.\n";
    }

    cout << "==========================================\n";
    cout << " Press any key to continue...\n";
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // 清空缓冲区
    cin.get(); // 阻塞等待按键
} 


// 获取点数字符串
std::string UI::getRank(Card::Rank rank) {
    switch (rank) {
        case Card::Rank::Ace: return "A";
        case Card::Rank::King: return "K";
        case Card::Rank::Queen: return "Q";
        case Card::Rank::Jack: return "J";
        case Card::Rank::Ten: return "10";
        case Card::Rank::Nine: return "9";
        case Card::Rank::Eight: return "8";
        case Card::Rank::Seven: return "7";
        case Card::Rank::Six: return "6";
        case Card::Rank::Five: return "5";
        case Card::Rank::Four: return "4";
        case Card::Rank::Three: return "3";
        case Card::Rank::Two: return "2";
        default: return "?";
    }
}

// 获取花色字符串
std::string UI::getSuitString(Card::Suit suit) {
    switch (suit) {
        case Card::Suit::Spades: return "♠";
        case Card::Suit::Hearts: return "♥";
        case Card::Suit::Diamonds: return "♦";
        case Card::Suit::Clubs: return "♣";
        default: return "?";
    }
}

// 比牌对手选择（显示序号列表）
int UI::selectOpponent(int current_id, const std::vector<Player*>& opponents) {
    std::cout << "\n========== CHALLENGE OPPONENT ==========\n";
    std::cout << "Remaining players:\n";
    for (size_t i = 0; i < opponents.size(); ++i) {
        std::cout << "  " << (i + 1) << ". " << opponents[i]->name 
                  << "\n";
    }
    std::cout << "Enter the number of the player to challenge: ";
    
    int choice;
    while (!(std::cin >> choice) || choice < 1 || choice > (int)opponents.size()) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input! Please enter a number between 1 and " << opponents.size() << ": ";
    }
    return choice - 1;  // 转换为索引
}

// 终极决战专用UI（华丽风格）
void UI::showUltimateShowdown(const Player players[], const std::vector<Player*>& active_players, int winner_id, int pot) {
    clearScreen();
    
    std::cout << ANSI_YELLOW << "\n================================================" << ANSI_RESET << std::endl;
    std::cout << ANSI_RED << "            ★ ULTIMATE SHOWDOWN ★" << ANSI_RESET << std::endl;
    std::cout << ANSI_YELLOW << "================================================" << ANSI_RESET << std::endl;
    std::cout << "  Total Pot: " << ANSI_GREEN << pot << " chips" << ANSI_RESET << std::endl;
    std::cout << ANSI_YELLOW << "================================================" << ANSI_RESET << std::endl;
    
    // 显示所有活跃玩家的手牌
    for (Player* p : active_players) {
        std::cout << "\n" << ANSI_CYAN << "PLAYER " << p->id + 1 << " (" << p->name << ")" << ANSI_RESET << std::endl;
        
        std::vector<std::string> lines(7, "");
        const Hand& hand = p->hand;
        for (int j = 0; j < hand.size(); ++j) {
            const Card& card = hand.getCard(j);
            std::string rank_str = getRank(card.getRank());
            std::string suit_str = getSuitString(card.getSuit());
            
            lines[0] += "┌─────────┐ ";
            lines[1] += (rank_str == "10") ? "│ 10      │ " : "│ " + rank_str + "       │ ";
            lines[2] += "│         │ ";
            lines[3] += "│    " + suit_str + "    │ ";
            lines[4] += "│         │ ";
            lines[5] += (rank_str == "10") ? "│      10 │ " : "│       " + rank_str + " │ ";
            lines[6] += "└─────────┘ ";
        }
        for (const auto& line : lines) {
            std::cout << "        " << line << "\n";
        }
        std::cout << std::endl;
    }
    
    // 找到获胜者对象
    const Player* winner = nullptr;
    for (const Player& p : std::vector<Player>(players, players + 5)) { // 注意实际玩家数量为5
        if (p.id == winner_id) {
            winner = &p;
            break;
        }
    }
    
    std::cout << ANSI_YELLOW << "================================================" << ANSI_RESET << std::endl;
    if (winner) {
        std::cout << ANSI_GREEN << "        WINNER: PLAYER " << winner->id + 1 << " (" << winner->name << ")" << ANSI_RESET << std::endl;
        std::cout << ANSI_GREEN << "        WINS " << pot << " CHIPS!" << ANSI_RESET << std::endl;
    } else {
        std::cout << ANSI_RED << "        ERROR: Winner not found!" << ANSI_RESET << std::endl;
    }
    std::cout << ANSI_YELLOW << "================================================" << ANSI_RESET << std::endl;
    
    std::cout << "\nPress any key to continue...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cin.get();
}