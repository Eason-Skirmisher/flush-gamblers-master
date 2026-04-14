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
- **游戏流程 (Flow):** 发牌 (Deal) → 轮流下注 (Betting Rounds) → 开牌比大小 (Showdown) → 结算 (Payout).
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

