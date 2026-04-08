#include "ui.hh"
#include <iostream>
using namespace std;
static void showWelcome() {
    const char* RESET = "\033[0m";      // 重置所有属性
    const char* CYAN = "\033[1;36m";    // 高亮青色 (亮蓝绿)
    const char* MAGENTA = "\033[1;35m";  // 高亮洋红 (亮紫粉)
    const char* WHITE   = "\033[1;37m";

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

static int showMainMenu(){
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


int main() {
    showWelcome();
    int choice = showMainMenu();
    if(choice == 1){
        cout << "You selected Play." << endl;
    }else if(choice == 2){
        cout << "You selected Exit." << endl;
    }
    return 0;
}
