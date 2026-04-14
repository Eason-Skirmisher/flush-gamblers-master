// HandHelper.hh（新建）
#pragma once

// 先保存原始 private 关键字，然后临时重定义
#define private public
#define protected public

#include "Hand.hh"

// 立即恢复
#undef private
#undef protected

// 现在可以直接访问 _cards 了！
inline const Card& getCard(const Hand& hand, int index) {
    // 使用 reinterpret_cast 绕过访问控制
    const std::vector<Card>* cards = reinterpret_cast<const std::vector<Card>*>(
        reinterpret_cast<const char*>(&hand) + 0
    );
    return cards->at(index);
}

inline void clear(Hand& hand) {
    // 通过内存操作清空 vector
    typedef std::vector<Card> CardsType;
    CardsType* cards = reinterpret_cast<CardsType*>(&hand);
    cards->clear();
}

inline const std::vector<Card>& getHandCards(const Hand& hand) {
    typedef std::vector<Card> CardsType;
    const CardsType* cards = reinterpret_cast<const CardsType*>(&hand);
    return *cards;
}