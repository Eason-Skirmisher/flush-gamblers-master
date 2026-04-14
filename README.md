# Flush Gamblers Game (Zajinhua) C++ Group Project
# 炸金花 C++ 小组项目
## 🪪 Group Members / 小组成员
- 2024900807 — 刘奕博（Eason）
- 2024904790 — 王恩奇（Akali）
- 2024902583 — 张效通（Jesko）
- 2024900796 — 张慧珍（Nancy）

## 🃏 炸金花 PVP 扑克游戏 (Zha Jin Hua PVP Card Game)

本项目是一个基于 C++ 控制台的多人扑克游戏，严格遵循标准 52 张牌规则，支持 4 名真人玩家（PVP）进行本地同屏竞技。

This project is a C++ console-based multiplayer card game. It strictly follows the standard 52-card rules, supporting 4 human players (PVP) for local split-screen competition.

---

## 🎲 游戏玩法 (Game Rules)

### 核心机制 (Core Mechanics)
- **牌型大小 (Hand Rankings):** 豹子 (Leopard) > 顺金 (Straight Flush) > 金花 (Flush) > 顺子 (Straight) > 对子 (Pair) > 单张 (High Card).
- **游戏流程 (Flow):** 游戏共三局，每一局共三个轮次。游戏开局每位玩家会获得三张手牌，同时在每小局的最开始自动下注100￥进入底池，然后按照顺序依次行动，每位玩家每一轮具有一次行动机会（默认可以看到自己的手牌），分别是1.弃牌2.跟注（若场上并未有玩家加注，则跟注则默认过牌，并不会扣除）3.加注（若有玩家选择加注，后面的玩家方可正常跟注）4.向某位玩家发起决斗。（败者将暂时离开本局游戏）
在三轮结束后，如果场上玩家存活数大于1，则自动触发最终比牌，牌型最大的玩家获得底池里的所有筹码。再游戏的末尾，我们将根据筹码进行排名。
- **Game Flow：The game consists of 3 full rounds, with each round containing 3 turns.
At the start of the game, each player receives 3 hand cards. At the beginning of each sub-round, every player automatically bets ¥100 into the pot. Players then take action in sequence, with each player getting one action opportunity per turn (default view their own hand cards). The available actions are:
Fold
Call (If no player has raised in the current round, a call will be treated as a check by default, and no additional chips will be deducted.)
Raise (If a player has raised in the current round, other players can raise or call.)
Challenge a duel against another player (the loser will sit out the current round temporarily)
After the 3 turns end, if more than one player remains in play, a final showdown is triggered automatically. The player with the strongest hand ranking wins all the chips in the pot.
At the end of the game, players will be ranked according to their total chips.

- **特色 (Features):** 仅展示自己的牌 (Hide Opponents' Cards)，PVP 专属交互界面。
---
- **1. 豹子 (Leopard)**
Three cards of the same rank. Example: AAA, 555, 101010
三张点数完全相同的牌，是炸金花最大牌型。
- **2. 顺金 (Straight Flush)**
Same suit + consecutive ranks. Example: A♠K♠Q♠, 5♥6♥7♥
同一花色 + 连续点数，仅次于豹子。
- **3. 金花 (Flush)**
Same suit, but NOT consecutive ranks. Example: A♠J♠7♠, K♥9♥5♥
同一花色，但点数不连续。
- **4. 顺子 (Straight)**
Consecutive ranks, but different suits. Example: A♠K♥Q♦, 6♣7♦8♥
点数连续，但花色不同。
- **5. 对子 (Pair)**
Two cards of the same rank, one different. Example: AA7, KK5, 229
恰好两张点数相同，第三张不同。
- **6. 单张 (High Card)**
No special pattern; only compare the highest card. Example: A♠J♦7♥
无任何组合，只比最大的一张牌。

tips：A 是最大的单张牌
A > K > Q > J > 10 > … > 2
A is the highest single card.

---

## 👥 团队成员与分工 (Team & Contributions)


| 成员 (Member) | 角色 (Role) | 职责描述 (Responsibilities) |
| :--- | :--- | :--- |
| **Eason (刘奕博)** | UI 交互 | 负责所有控制台界面绘制、玩家输入接收、美化显示逻辑，调试代码。 |
| | UI & Interaction | Handles all console rendering, player input collection, and visual logic, Debug code. |
| **Jesko (张效通)** | 卡牌&核心逻辑优化 | 负责牌库生成、洗牌算法、牌面格式化；辅助实现游戏行为逻辑、行为优化、UI优化、游戏内容更新、调试代码。 |
| | Card System | Manages deck generation, shuffling algorithms and card formatting; implements core game logic, behavior optimization, UI optimization, game content update, and debugging. |
| **Nancy (张慧珍)** | 规则算法 | 负责判定牌型、编写比大小逻辑、筛选最终赢家。 |
| | Rule Algorithm | Implements hand evaluation, comparison logic, and determines the final winner. |
| **Akali (王恩奇)** | 主控与数据 | 负责玩家数据结构、PVP 下注流程、主函数串联、CMake 配置、错误处理。 |
| | Main Control | Manages player data, PVP betting flow, main function integration, CMake setup, and error handling. |

注意事项：
1.当你筹码为0时，即使你赢得了本局游戏，你也会被踢出，因为我们并不提倡all in，小赌怡情，大赌伤身。这是本游戏为赌徒做的惩罚彩蛋！
2.当你的筹码小于上一位玩家的跟注时，你无法选择加注，如果你非要选择加注，那么将跳过你的回合，这是对笨蛋的惩罚！若你选择跟注，你将自动all in，但是即使你获胜，也会输掉比赛，拿不到筹码。原因可见1.
3.本游戏最终解释权归Team Flush-gamblers所有。

Warning：
If your chips reach 0, you will be eliminated even if you win the current round. We do not encourage all-in play — small gambling is for fun, while excessive betting harms oneself. This is a penalty Easter egg in the game for reckless gamblers.
If your chips are less than the previous player’s call amount, you are not allowed to raise. If you insist on choosing to raise, your turn will be skipped as a penalty for foolish play. If you choose to call, you will automatically go all-in. However, even if you win the showdown, you will still lose the round and receive no chips — see Note 1 for the reason.
Team Flush-gamblers reserves the final right of interpretation for this game