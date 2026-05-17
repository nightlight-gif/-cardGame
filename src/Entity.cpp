#include "Entity.h"
#include <iostream>
#include <algorithm>
#include <random>
#include <ctime>
void Player::drawCard(int amount){
    for(int i=0;i<amount;i++){
        if (hand.size() >= 5) break;
        if(deck.empty()){
            if(discardPile.empty())return;
            deck=discardPile;
            discardPile.clear();
            int n=deck.size();
            for(int j=n-1;j>0;j--){
                int k=rand()%(j+1);
                std::swap(deck[j],deck[k]);
            }

        }
        if(!deck.empty()){
            hand.push_back(deck.back());
            deck.pop_back();
        }
    }
}

void Player::takeDamage(int damage){
    if(damage>DEF)HP-=(damage-DEF);
    if(HP<0) HP=0;
}
warrior::warrior():Player(100){
    Combo=0;
    nextReq=Tag::None;
    Coin=2;
}
int warrior::getCoin(){
    return Coin;
}
void warrior::ComboReached(){
    if(Combo>0 && Combo%5==0){
        drawCard(1);
    }
}
bool warrior::PlayCardLogic(Card& card){
    if(card.tag==Tag::B && !UseB){
        std::cout << "目前無法使用B牌！" << std::endl;
        return false;
    }
    if(Combo==0){
        if(this->Coin>0){
            this->Coin --;
            Combo=1;
            this->ATK+=card.atk;
            this->DEF+=card.def;
            ExecuteEffect(card.effect);
            nextReq=card.nextReq;
            pendingComboEffect=card.effect;
        }
        else{
            std::cout << "無硬幣且不在連擊狀態，無法出牌！" << std::endl;
            return false;
        }
    }
    else{
        this->ATK+=card.atk;
        this->DEF+=card.def;
        ExecuteEffect(card.effect);
        if(card.tag==nextReq || nextReq==Tag::Any || card.tag==Tag::Any){
            Combo++;
            ComboReached();
            nextReq=card.nextReq;
            ExecuteCombo(pendingComboEffect);

        }
        else{
            if(is_Fail_End_Turn){
                EndCombo();
                is_Fail_End_Turn=false;
                Coin=0;
            }
            EndCombo();
        }
        pendingComboEffect=card.effect;
    }

    return true;
}
void warrior::EndCombo(){
    Combo=0;
    nextReq=Tag::None;
    this->UseB=true;
    is_Fail_End_Turn=false;
}
void warrior::ExecuteEffect(CardEffect target){
    switch(target){
        case CardEffect::FAIL_END_TURN:
            is_Fail_End_Turn=true;
            break;
        case CardEffect::RECOVER_COIN_IF_COMBO_0:
            if(Combo==1) Coin++;
            break;
        case CardEffect::START_DRAW:
            if(Combo==1)drawCard(1);
            break;
        case CardEffect::LOCK_B_CARD:
            HP-=2;
            UseB=false;
            //實作只能使用A牌的邏輯(不能用B牌)
            break;
        case CardEffect::COMBO_BUFF_ATK:
            ATK+=Combo;
            EndCombo();
            break;
        case CardEffect::MONSTER_BUFF_DRAW:
            //實作怪物增強並抽牌的邏輯
            Buffenemy=true;
            drawCard(1);
            break;
        case CardEffect::RANDOM_DEF:
            DEF+=rand()%9; //隨機增加0-8點防禦
            break;
        case CardEffect::ODD_EVEN_BUFF:
            if(Combo%2==0) DEF+=3; //偶數連擊增加防禦
            else ATK+=3; //奇數連擊增加攻擊
            break;


    }
}
void warrior::ExecuteCombo(CardEffect target){
    switch(target){
        case CardEffect::RANDOM_DEF:
            DEF-=3;
            break;
        case CardEffect::END_COMBO_DRAW:
            drawCard(1);
            EndCombo();
            break;
        case CardEffect::PERMANENT_BUFF_DEF:
            BaseDEF+=1;
            break;
        case CardEffect::MONSTER_BUFF_DRAW:
            drawCard(1);
            break;
        case CardEffect::DRAW_IF_NO_A:
        {
            bool hasA=false;
            for(const Card& c:hand){
                if(c.tag==Tag::A){
                    hasA=true;
                    break;
                }
            }
            if(!hasA) drawCard(1);
        }
        case CardEffect::LOCK_B_CARD:
            ATK+=3;
            break;

        break;

    }
}
void Player::ResetForNextTurn(){
    ATK=BaseATK;
    DEF=BaseDEF;
    discardHand();
    drawCard(5);
}
void warrior::ResetForNextTurn(){
    Player::ResetForNextTurn();
    EndCombo();
    pendingComboEffect = CardEffect::None;
    Coin=maxCoin;
    DEF = BaseDEF;
    Combo=0;

}
void Player::discardHand(){
    while(!hand.empty()){
        discardPile.push_back(hand.back());
        hand.pop_back();
    }
    hand.clear();
}


void Player::ShuffleDeck() {
    if (deck.empty()) return;
    std::random_device rd;
    std::mt19937 g(rd());

    std::shuffle(deck.begin(), deck.end(), g);
}
void warrior::InitBasicDeck(){
    deck.clear();
    deck.push_back(CardDatabase::getCard(CardID::START_DRAW));
    deck.push_back(CardDatabase::getCard(CardID::LOCK_B_CARD));
    deck.push_back(CardDatabase::getCard(CardID::END_COMBO_DRAW));
    deck.push_back(CardDatabase::getCard(CardID::FAIL_END_TURN));
    deck.push_back(CardDatabase::getCard(CardID::MONSTER_BUFF_DRAW));
    deck.push_back(CardDatabase::getCard(CardID::RANDOM_DEF));
    deck.push_back(CardDatabase::getCard(CardID::RANDOM_DEF));
    deck.push_back(CardDatabase::getCard(CardID::RANDOM_DEF));
    deck.push_back(CardDatabase::getCard(CardID::PERMANENT_BUFF_DEF));
    deck.push_back(CardDatabase::getCard(CardID::END_COMBO_DRAW));

    ShuffleDeck();
}