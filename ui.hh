#ifndef UI_H
#define UI_H
#include <iostream>
#include <string>
#include <vector>
#include "Card.hh"
#include "Player.hh"

class UI {
public:
    // 1. 菜单与初始化
    static void showWelcome();    // 打印欢迎界面
    static int showMainMenu();    // 显示主菜单，返回1(开始)/2(退出)

    // 2. 游戏过程显示
    static void displayTable(const std::vector<Player>& players, int current_player_id, int pot, int round_number); // 扩展pot参数并声明，贴合实际使用
    //static void displayHandSelf(const Card hand[], bool show_all = true);     // 显示自己的牌
    //更改
    static void displayHandSelf(const Hand& hand, bool show_all = true);       
    static void displayHandOpponent(int player_id, bool folded);                     // 显示对手状态(弃牌/未弃牌)

    // 3. 交互输入
    static int getPlayerAction(int player_id, int min_bet, int player_chips);        // 获取玩家操作(1/2/3)
    static int getRaiseAmount(int min_raise, int max_raise);                        // 获取加注金额
    static bool askContinue();                                                       // 补充声明：询问是否继续游戏

    // 4. 结算显示
    //static void showShowdown(const Player players[], int winner_id, int pot);        // 扩展pot参数并声明，贴合实际使用
    //更改
    static void showShowdown(const Player players[], int winner_id, int pot);
    static void showResult(int player_id, int chips_won);                            // 显示单局结果

    // 工具方法：清屏（私有化，外部无需调用）
    static void clearScreen();
    // 工具方法：牌面转换（私有化，内部使用，对接2号cardToString前的兼容）
    static std::string getRank(Card::Rank rank);      
    static std::string getSuitString(Card::Suit suit);

    // 新增：比牌时显示对手列表并返回序号
    static int selectOpponent(int current_id, const std::vector<Player*>& opponents);
    
    // 新增：终极决战专用UI
    static void showUltimateShowdown(const Player players[], const std::vector<Player*>& active_players, int winner_id, int pot);
};

// 全局ANSI颜色常量（统一一套，无重复）
#define ANSI_RESET   "\x1B[0m"
#define ANSI_CYAN    "\x1B[1;36m"
#define ANSI_MAGENTA "\x1B[1;35m"
#define ANSI_WHITE   "\x1B[1;37m"
#define ANSI_GREEN   "\x1B[32m"
#define ANSI_YELLOW  "\x1B[33m"
#define ANSI_BLUE    "\x1B[34m"
#define ANSI_RED     "\x1B[31m"
#define ANSI_GRAY    "\x1B[90m"

#endif