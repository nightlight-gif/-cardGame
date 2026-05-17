#ifndef CARD_H
#define CARD_H
#include <string>
#include <vector>
enum class Tag{
        None,
        A,
        B,
        Any
    };
enum class CardEffect{
    None,
    END_COMBO_DRAW,//閃躲
    COMBO_BUFF_ATK,//瘋狂連打
    PERMANENT_BUFF_DEF,//加固
    START_DRAW,//好的開始
    FAIL_END_TURN,//重拳
    LOCK_A_CARD,//龜縮
    LOCK_B_CARD,//捨身一擊
    RANDOM_DEF,//不穩定的格擋
    DRAW_IF_NO_A,//深呼吸
    MONSTER_BUFF_DRAW,//挑釁
    ODD_EVEN_BUFF,//節奏感
    COIN_TO_HP_LIMIT,//餘裕
    RECOVER_COIN_IF_COMBO_0//沉穩應對
};
enum class CardID {
    END_COMBO_DRAW = 0,
    COMBO_BUFF_ATK = 1,
    PERMANENT_BUFF_DEF = 2,
    START_DRAW = 3,
    FAIL_END_TURN = 4,
    LOCK_A_CARD = 5,
    LOCK_B_CARD = 6,
    RANDOM_DEF = 7,
    DRAW_IF_NO_A = 8,
    MONSTER_BUFF_DRAW = 9,
    ODD_EVEN_BUFF = 10,
    COIN_TO_HP_LIMIT = 11,
    RECOVER_COIN_IF_COMBO_0 = 12
};
class Card{
    public:
    CardID id;
    std::string name;
    Tag tag;
    Tag nextReq;
    int atk=0;
    int def=0;
    CardEffect effect;
    Card(CardID id, std::string name, Tag tag, Tag nextReq, int atk, int def, CardEffect effect):id(id),name(name),tag(tag),nextReq(nextReq),atk(atk),def(def),effect(effect){}
    Card() = default;
};
#endif
