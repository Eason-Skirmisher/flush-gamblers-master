#include <iostream>
#include <string>
#include <vector>
#include "../Card/card.hh"
#include "../Player/player.hh"
#ifndef UI_H
#define UI_H

class UI {
private:
    static void clearScreen();
public:
    // 1. 菜单与初始化
    static void showWelcome(); // 打印欢迎界面
    static int showMainMenu(); // 显示主菜单，返回用户选择 (1:开始, 2:退出)
    
    // 2. 游戏过程显示
    static void displayTable(const Player players[], int current_player_id, int pot); // 显示底池、玩家状态
    static void displayHandSelf(const Card hand[], int size, bool show_all = true); // 显示自己的牌
    static void displayHandOpponent(int player_id, bool folded); // 仅显示对手状态
    
    // 3. 交互输入
    static int getPlayerAction(int player_id, int min_bet, int player_chips); // 提示玩家操作，返回动作代码
    static int getRaiseAmount(int min_raise, int max_raise); // 当玩家选择加注时，询问金额
    static bool askContinue(); // 询问是否继续游戏
    
    // 4. 结算显示
    static void showShowdown(const Player players[], int winner_id, int pot); // 开牌阶段，显示所有人的牌
    static void showResult(int player_id, int chips_won); // 显示单局结果
};


#endif