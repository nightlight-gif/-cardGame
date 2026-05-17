#include "CardDatabase.h"
#include <stdexcept>

std::unordered_map<CardID, Card> CardDatabase::dictionary;
void CardDatabase::initialize() {
    dictionary.clear();
    dictionary[CardID::START_DRAW]={
        CardID::START_DRAW,
        "好的開始",
        Tag::Any,
        Tag::Any,
        2,
        0,
        CardEffect::START_DRAW,
    };
    dictionary[CardID::END_COMBO_DRAW]={
        CardID::END_COMBO_DRAW,
        "閃躲",
        Tag::A,
        Tag::Any,
        0,
        2,
        CardEffect::END_COMBO_DRAW,    
    };
    dictionary[CardID::COMBO_BUFF_ATK]={
        CardID::COMBO_BUFF_ATK,
        "瘋狂連打",
        Tag::A,
        Tag::None,
        0,
        0,
        CardEffect::COMBO_BUFF_ATK,    
    };
    dictionary[CardID::PERMANENT_BUFF_DEF]={
        CardID::PERMANENT_BUFF_DEF,
        "加固",
        Tag::B,
        Tag::B,
        0,
        4,
        CardEffect::PERMANENT_BUFF_DEF,    
    };
    dictionary[CardID::FAIL_END_TURN]={
        CardID::FAIL_END_TURN,
        "重拳",
        Tag::A,
        Tag::A,
        6,
        0,
        CardEffect::FAIL_END_TURN,    
    };
    dictionary[CardID::LOCK_A_CARD]={
        CardID::LOCK_A_CARD,
        "龜縮",
        Tag::B,
        Tag::B,
        0,
        8,
        CardEffect::LOCK_A_CARD,    
    };
    dictionary[CardID::LOCK_B_CARD]={
        CardID::LOCK_B_CARD,
        "捨身一擊",
        Tag::A,
        Tag::A,
        7,
        0,
        CardEffect::LOCK_B_CARD,    
    };
    dictionary[CardID::RANDOM_DEF]={
        CardID::RANDOM_DEF,
        "不穩定的格擋",
        Tag::B,
        Tag::B,
        0,
        0,
        CardEffect::RANDOM_DEF,    
    };
    dictionary[CardID::DRAW_IF_NO_A]={
        CardID::DRAW_IF_NO_A,
        "深呼吸",
        Tag::B,
        Tag::Any,
        0,
        2,
        CardEffect::DRAW_IF_NO_A,    
    };
    dictionary[CardID::MONSTER_BUFF_DRAW]={
        CardID::MONSTER_BUFF_DRAW,
        "挑釁",
        Tag::Any,
        Tag::Any,
        3,
        0,
        CardEffect::MONSTER_BUFF_DRAW,    
    };
    dictionary[CardID::ODD_EVEN_BUFF]={
        CardID::ODD_EVEN_BUFF,
        "節奏感",
        Tag::A,
        Tag::Any,
        1,
        0,
        CardEffect::ODD_EVEN_BUFF,    
    };
    dictionary[CardID::COIN_TO_HP_LIMIT]={
        CardID::COIN_TO_HP_LIMIT,
        "餘裕",
        Tag::B,
        Tag::Any,
        0,
        5,
        CardEffect::COIN_TO_HP_LIMIT,    
    };
    dictionary[CardID::RECOVER_COIN_IF_COMBO_0]={
        CardID::RECOVER_COIN_IF_COMBO_0,
        "沉穩應對",
        Tag::B,
        Tag::Any,
        0,
        4,
        CardEffect::RECOVER_COIN_IF_COMBO_0,    
    };
    


}
Card CardDatabase::getCard(CardID id) {
    auto it = dictionary.find(id);
    if (it != dictionary.end()) {
        return it->second;
    } else {
        throw std::runtime_error("Card ID not found in database");
    }
}
