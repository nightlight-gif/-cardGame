#include "monster.h"
#include "Entity.h"

void monster::takeDamage(int damage) {
    int actualDamage = damage - DEF;
    if (actualDamage < 0) actualDamage = 0;
    if (hasHardening && actualDamage > 35) actualDamage = 35;
    HP -= actualDamage;
    if(HP < 0) HP = 0;
    if (HP == 0) isAlive = false;
}

void monster::upgradeFromNormalCard() {
    BaseATK += 1;
    ATK = BaseATK;
    maxHP += GrowHP;
    HP = maxHP;
    isAlive = true;
}

void monster::upgradeFromEpicCard() {
    BaseATK += 1;
    ATK = BaseATK;
    GrowATK += 1.0f;
    maxHP += GrowHP + 10;
    HP = maxHP;
    isAlive = true;
}

void monster::upgradeFromLegendCard() {
    BaseATK += 2;
    ATK = BaseATK;
    GrowATK += 1.0f;
    maxHP += GrowHP + 10;
    HP = maxHP;
    isAlive = true;
}

void monster::applyEpicBuff(EpicBuffType buffType) {
    switch(buffType){
        case EpicBuffType::HONING:
            BaseATK += 2;
            ATK = BaseATK;
            break;
        case EpicBuffType::FERAL:
            GrowATK += 0.5f;
            break;
        case EpicBuffType::BLOODLUST:
            hasBloodlust = true;
            break;
        case EpicBuffType::LACERATE:
            hasLacerate = true;
            break;
        case EpicBuffType::HEAVY_STUN:
            hasHeavyStun = true;
            break;
        case EpicBuffType::HARDENING:
            hasHardening = true;
            break;
        case EpicBuffType::PARRY:
            hasParry = true;
            break;
        case EpicBuffType::TENACITY:
            maxHP += 30;
            break;
        case EpicBuffType::BARBS:
            hasBarbs = true;
            break;
        case EpicBuffType::CHILL:
            hasChill = true;
            break;
        case EpicBuffType::THICK_HIDE:
            BaseDEF += 5; 
            break;
    }
}

void monster::ResetForNextTurn(Player* player) {
    this->DEF = BaseDEF;
    this->ATK += (int)GrowATK;
    if(buffenemy) {
        ATK += 1; // 挑釁效果是增加 1 點攻擊
        buffenemy = false; // 重置增強狀態
    }
}

void monster::ExecuteTurn(Player* player) {
    if(!isAlive) return;
    
    int damage = ATK;
    player->takeDamage(damage);
    

    if(hasBloodlust && damage > player->DEF) {
        HP += 3;
        if(HP > maxHP) HP = maxHP;
    }
}