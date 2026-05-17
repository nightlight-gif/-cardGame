#include "BattleManager.h"
#include <cstdlib>
void BattleManager::ProcessPlayerTurn(){
    if(!currentMonster->isAlive){
        return;
    }
    if(ui->IsEndTurnButtonClicked()){
        engine->EndPlayerTurn();
        currentState=BattleState::MONSTER_TURN;
        return;
    }
    int clickedIndex = ui->GetClickedCardIndex(player->hand, false);
    if(clickedIndex != -1){
        Card& selectedCard = player->hand[clickedIndex];
        PlayResult result = engine->PlayCard(selectedCard);
        if (result == PlayResult::SUCCESS) {
            player->discardPile.push_back(selectedCard);
            player->hand.erase(player->hand.begin() + clickedIndex);
        } else if (result == PlayResult::FORCED_END_TURN) {
            engine->EndPlayerTurn();
            currentState=BattleState::MONSTER_TURN;
        }
    }
}
void BattleManager::ProcessMonsterTurn(){
    if(player->HP <= 0){
        currentState=BattleState::GAME_OVER;
        return;
    }
    else if(!currentMonster->isAlive){
        player->BaseDEF=0;
        GenerateCardChoices();
        currentState=BattleState::REWARD_CARD_SELECT;
        return;
    }
    else{
        currentState=BattleState::PLAYER_TURN;
    }
    player->ResetForNextTurn();

}
void BattleManager::ProcessCardSelectPhase(){
    int clickedIndex = ui->GetClickedCardIndex(cardChoices,true);
    if(clickedIndex != -1){
        Card& selectedCard = cardChoices[clickedIndex];
        player->deck.push_back(selectedCard);
        cardChoices.clear();
        if(currentLevel==3 || currentLevel==5 || currentLevel==8 || currentLevel==10){
            GenerateEpicBuffChoices();
            currentState=BattleState::REWARD_BUFF_SELECT;
        }
        else currentState=BattleState::NEXT_LEVEL_INIT;
    }
}
void BattleManager::ProcessBuffSelectPhase(){
    return;//暫不實作
}
void BattleManager::InitNextLevel(){
    currentLevel++;
    if(currentLevel>MAX_LEVEL){
        currentState=BattleState::GAME_OVER;
        return;
    }
    // 根據 currentLevel 初始化新的怪物
    //printf("[DEBUG] 1. 升級前 -> HP: %d, maxHP: %d\n", currentMonster->HP, currentMonster->maxHP);
    currentMonster->upgradeFromNormalCard();
    //printf("[DEBUG] 2. 升級後 -> HP: %d, maxHP: %d\n", currentMonster->HP, currentMonster->maxHP);

    player->ResetForNextTurn();
    currentMonster->ResetForNextTurn(player);

    printf("[DEBUG] 3. 重置後 -> HP: %d, maxHP: %d\n", currentMonster->HP, currentMonster->maxHP);
    currentState=BattleState::PLAYER_TURN;
}

void BattleManager::GenerateCardChoices(){
    cardChoices.clear();
    int minIndex = 0;
    int maxIndex = 12; 
    int poolSize = (maxIndex - minIndex) + 1;
    while (cardChoices.size() < 3) {
        int randomIndex = minIndex + (rand() % poolSize);
        Card newCard = CardDatabase::getCard(static_cast<CardID>(randomIndex));
        cardChoices.push_back(newCard);
    }
}
void BattleManager::GenerateEpicBuffChoices(){
    return;//暫不實作
}


BattleManager::BattleManager(Player* p, monster* m,UI* u):
    player(p), currentMonster(m), ui(u), currentLevel(1), currentState(BattleState::PLAYER_TURN) {
        engine = new BattleEngine(player, currentMonster);
    }
BattleManager::~BattleManager(){
    delete engine;
}
void BattleManager::Update(){
    switch(currentState){
        case BattleState::PLAYER_TURN:
            ProcessPlayerTurn();
            break;
        case BattleState::MONSTER_TURN:
            ProcessMonsterTurn();
            break;
        case BattleState::REWARD_CARD_SELECT:
            ProcessCardSelectPhase();
            break;
        case BattleState::REWARD_BUFF_SELECT:
            ProcessBuffSelectPhase();
            break;
        case BattleState::NEXT_LEVEL_INIT:
            InitNextLevel();
            break;
        case BattleState::GAME_OVER:
            break;
    }
}
void BattleManager::Draw(){
    ui->DrawBattleState(player, currentMonster, currentLevel);
    DrawText(TextFormat("DEBUG Hand Size: %d", (int)player->hand.size()), 10, 10, 20, YELLOW);
    DrawText(TextFormat("DEBUG Deck Size: %d", (int)player->deck.size()), 10, 40, 20, YELLOW);
    switch(currentState){
        case BattleState::PLAYER_TURN:
            ui->DrawPlayerHand(player->hand);
            break;
        case BattleState::REWARD_CARD_SELECT:
            ui->DrawCardChoices(cardChoices);
            break;
        case BattleState::GAME_OVER:
            if(player->HP<=0) ui->DrawGameOverScreen();
            else ui->DrawVictoryScreen();
            break;
        default:
            break;
    }
    
}

void BattleManager::EnterRewardPhase() {
    if (currentState == BattleState::PLAYER_TURN || currentState == BattleState::MONSTER_TURN) {
        
        
        GenerateCardChoices(); 
        currentState = BattleState::REWARD_CARD_SELECT; 
    }
}

bool BattleManager::IsMonsterDead() const {
    if (currentState == BattleState::PLAYER_TURN || currentState == BattleState::MONSTER_TURN) {
        return currentMonster != nullptr && currentMonster->HP <= 0;
    }
    return false;
}