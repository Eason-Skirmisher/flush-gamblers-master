#include "ui.hh"
using namespace std;
const char* RESET = "\033[0m";
const char* CYAN = "\033[1;36m";
const char* MAGENTA = "\033[1;35m";
const char* WHITE = "\033[1;37m";
const char* GREEN = "\033[1;32m";
const char* YELLOW = "\033[1;33m";
const char* BLUE = "\033[1;34m";
const char* RED = "\033[1;31m";
const char* GRAY = "\033[90m";

#define ANSI_RESET "\x1B[0m"
#define ANSI_RED "\x1B[31m"
#define ANSI_GREEN "\x1B[32m"
#define ANSI_YELLOW "\x1B[33m"
#define ANSI_BLUE "\x1B[34m"

void UI::clearScreen() {
    #ifdef _WIN32
        system("cls"); // 如果是 Windows，执行 cls
    #else
        system("clear"); // 如果是 Linux/macOS，执行 clear
    #endif
}

std::string getRankString(Rank rank) {
    switch (rank) {
        case Rank::Ace: return "A";
        case Rank::King: return "K";
        case Rank::Queen: return "Q";
        case Rank::Jack: return "J";
        case Rank::Ten: return "10";
        case Rank::Nine: return "9";
        case Rank::Eight: return "8";
        case Rank::Seven: return "7";
        case Rank::Six: return "6";
        case Rank::Five: return "5";
        case Rank::Four: return "4";
        case Rank::Three: return "3";
        case Rank::Two: return "2";
        default: return "?";
    }
}

std::string getSuitString(Suit suit) {
    switch (suit) {
        case Suit::Spades: return "♠";
        case Suit::Hearts: return "♥";
        case Suit::Diamonds: return "♦";
        case Suit::Clubs: return "♣";
        default: return "?";
    }
}

void UI::showWelcome() {
    cout << CYAN;
    cout << R"( ______  _      _    _   _____  _    _           _____            __  __  ____   _       ______  _____    _____)" << endl;

    cout << MAGENTA;
    cout << R"(|  ____|| |    | |  | | / ____|| |  | |         / ____|    /\    |  \/  ||  _ \ | |     |  ____||  __ \  / ____|)" << endl;

    cout << CYAN;
    cout << R"(| |__   | |    | |  | || (___  | |__| | ______ | |  __    /  \   | \  / || |_) || |     | |__   | |__) || (___  )" << endl;

    cout << MAGENTA;
    cout << R"(|  __|  | |    | |  | | \___ \ |  __  ||______|| | |_ |  / /\ \  | |\/| ||  _ < | |     |  __|  |  _  /  \___ \ )" << endl;

    cout << CYAN;
    cout << R"(| |     | |____| |__| | ____) || |  | |        | |__| | / ____ \ | |  | || |_) || |____ | |____ | | \ \  ____) |)" << endl;

    cout << MAGENTA;
    cout << R"(|_|     |______|\____/ |_____/ |_|  |_|         \_____|/_/    \_\|_|  |_||____/ |______||______||_|  \_\|_____/ )" << endl;


    cout << WHITE;
    cout << R"(                                          
                __        
 _      _____  / /________  ____ ___  ___ 
| | /| / / _ \/ / ___/ __ \/ __ `__ \/ _ \
| |/ |/ /  __/ / /__/ /_/ / / / / / /  __/
|__/|__/\___/_/\___/\____/_/ /_/ /_/\___/ 
                                          )" << endl;
    cout << RESET << endl;

    cout << "Press any key to enter the game..." << endl;
}

int UI::showMainMenu(){
    cout << "==========================================" << endl;
    cout << "             MAIN MENU                     " << endl;
    cout << "==========================================" << endl;
    cout << "             [1] Play" << endl;
    cout << "             [2] Exit" << endl;
    cout << "==========================================" << endl;
    cout << "\nPlease select your choice: ";
    int choice;
    cin >> choice;
    return choice;
}

void UI::displayTable(const Player players[], int current_player_id, int pot){
    clearScreen();

    cout << YELLOW << "\n================================================" << RESET << endl;
    cout << "        POKER TABLE | TOTAL POT: " << GREEN << pot << " CHIPS" << RESET << endl;
    cout << YELLOW << "================================================" << RESET << endl;

    for (int i = 0; i < 4; i++) {
        cout << "PLAYER " << i+1 << " | " << CYAN << players[i].name << RESET;

        if (i == current_player_id) {
            cout << BLUE << " (CURRENT TURN ⚡)" << RESET;
        }

        if (players[i].is_folded) {
            cout << GRAY << " (FOLDED ❌)" << RESET;
        }

        cout << "\nCHIPS: " << GREEN << players[i].chips << RESET << "\n" << endl;
    }

    cout << YELLOW << "================================================" << RESET << endl;
}

void UI::displayHandSelf(const Card hand[], bool show_all = true) {
    const int CARDS_PER_HAND = 3;
    std::vector<std::string> lines(7, "");

    // 顶部标题框
    std::cout << "\n==========================================\n";
    std::cout << "              YOUR HAND\n";
    std::cout << "==========================================\n";

    for (int i = 0; i < CARDS_PER_HAND; i++) {
        if (show_all) {
            std::string r = getRankString(hand[i].rank);
            std::string s = getSuitString(hand[i].suit);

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

    // 输出牌
    for (const auto& line : lines) {
        std::cout << line << "\n";
    }

    // 底部框
    std::cout << "==========================================\n\n";
}

void UI::displayHandOpponent(int player_id, bool folded) {
    std::cout << "Player " << player_id + 1 << ": ";
    
    if (folded) {
        std::cout << ANSI_RED << "❌ Folded" << ANSI_RESET << std::endl;
    } else {
        // 显示3张背面朝上的牌
        std::vector<std::string> lines(7, "");
        
        for (int i = 0; i < 3; i++) {
            lines[0] += "┌─────────┐ ";
            lines[1] += "│ ░░░░░░░ │ ";
            lines[2] += "│ ░░░░░░░ │ ";
            lines[3] += "│ ░░░░░░░ │ ";
            lines[4] += "│ ░░░░░░░ │ ";
            lines[5] += "│ ░░░░░░░ │ ";
            lines[6] += "└─────────┘ ";
        }
        
        for (const auto& line : lines) {
            std::cout << line << std::endl;
        }
    }
}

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
    cout << "==========================================" << endl;
    cout << " Choose action: ";
    cin >> action;

    while (action < 1 || action > 3) {
        cout << " Invalid input! Enter 1-3: ";
        cin >> action;
    }

    return action;
}

int UI::getRaiseAmount(int min_raise, int max_raise) {
    int amount;

    cout << "\n==========================================" << endl;
    cout << "              RAISE AMOUNT" << endl;
    cout << "==========================================" << endl;
    cout << " Range: " << min_raise << " ~ " << max_raise << " chips" << endl;
    cout << " Enter amount: ";
    cin >> amount;

    while (amount < min_raise || amount > max_raise) {
        cout << " Invalid! Enter " << min_raise << "-" << max_raise << ": ";
        cin >> amount;
    }

    return amount;
}

bool UI::askContinue() {
    char choice;

    cout << "\n==========================================" << endl;
    cout << "          CONTINUE THE GAME?" << endl;
    cout << "==========================================" << endl;
    cout << " Continue? (y/n): ";
    cin >> choice;

    while (choice != 'y' && choice != 'Y' && choice != 'n' && choice != 'N') {
        cout << " Invalid input! Enter y/n: ";
        cin >> choice;
    }

    return (choice == 'y' || choice == 'Y');
}
