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
    RECOVER_COIN_IF_COMBO_0,//沉穩應對

    //史詩卡
    EXPLODE,//連環爆發
    COMBO_COIN,//黃金律動
    RECOVER,//生命汲取
    CRAZY_DRAW,//快速裝填
    AIR_ATTACK,//烈空斬
    SHIELD_WALL,//盾牆
    COMBO_ATK,//連擊狂熱    
    SHIELD_BASH,//盾擊
    DETECT,//破綻偵測
    IRON_WIND,//鋼鐵旋風
    READY_TO_STRIKE,//蓄勢

    //傳說卡
    DEF_DELAY,//絕對防禦
    FATE,//命運
    COMBO_CHANGE,//狂戰士之魂
    FAIR_TRADE,//均衡天秤
    LEGENDARY_COMBO,//傳說之證
    LAST_STAND//最後的決斷

    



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
    RECOVER_COIN_IF_COMBO_0 = 12,

     //史詩卡
    EXPLODE=13,//連環爆發
    COMBO_COIN=14,//黃金律動
    RECOVER=15,//生命汲取
    CRAZY_DRAW=16,//快速裝填
    AIR_ATTACK=17,//烈空斬
    SHIELD_WALL=18,//盾牆
    COMBO_ATK=19,//連擊狂熱
    SHIELD_BASH=20,//盾擊
    DETECT=21,//破綻偵測
    IRON_WIND=22,//鋼鐵旋風
    READY_TO_STRIKE=23,//蓄勢

    //傳說卡
    DEF_DELAY=24,//絕對防禦
    FATE=25,//命運
    COMBO_CHANGE=26,//狂戰士之魂
    FAIR_TRADE=27,//均衡天秤
    LEGENDARY_COMBO=28,//傳說之證
    LAST_STAND=29//最後的決斷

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
