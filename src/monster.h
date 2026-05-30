#ifndef MONSTER_H
#define MONSTER_H
#include "Entity.h"

enum class EpicBuffType{
    HONING,// 增加 BaseATK+2
    FERAL,// 增加 GrowATK+0.5
    BLOODLUST,// 造成傷害後回復 HP+3
    LACERATE,// 造成傷害後，玩家下回合抽牌 -1
    HEAVY_STUN,// 造成傷害後，25% 機率玩家下回合 coin -1
    THICK_HIDE,//DEF+5 
    HARDENING,// 單次受傷最高不超過 35
    PARRY,// 玩家 Combo=3 時，怪物 DEF+5
    TENACITY,// 最大 HP+30
    BARBS,// 玩家打出 A 卡時受到 1 傷害
    CHILL// 每回合第一個 Coin 內的 A 卡 ATK-1
};
class monster{
    public:
    std::string name = "Slime";
    int HP=5;
    int maxHP=5;
    int ATK=0;
    int DEF=0;
    int BaseATK=5;
    float GrowATK=1.0;
    int BaseDEF = 0;
    int GrowHP =20;

    bool isAlive=true;
    bool hasBloodlust = false;
    bool hasLacerate = false;
    bool hasHeavyStun = false;
    bool hasHardening = false;
    bool hasParry = false;
    bool hasBarbs = false;
    bool hasChill = false;
    bool buffenemy = false;
    void takeDamage(int damage);
    void upgradeFromNormalCard();
    void upgradeFromEpicCard();
    void upgradeFromLegendCard();
    void applyEpicBuff(EpicBuffType buffType);
    void ResetForNextTurn(Player* player);
    void ExecuteTurn(Player* player);

};
#endif
