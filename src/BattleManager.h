#ifndef BATTLEMANAGER_H
#define BATTLEMANAGER_H

#include <vector>
#include "Entity.h"
#include "monster.h"
#include "BattleEngine.h"
#include "UI.h"

enum class BattleState {
    PLAYER_TURN,        
    MONSTER_TURN,       
    REWARD_CARD_SELECT, 
    REWARD_BUFF_SELECT, 
    NEXT_LEVEL_INIT,    
    GAME_OVER
};

class BattleManager {
    Player* player;
    monster* currentMonster;
    UI* ui;
    BattleEngine* engine;
    int currentLevel;
    const int MAX_LEVEL = 11;
    BattleState currentState;

    std::vector<Card> cardChoices;         
    std::vector<EpicBuffType> buffChoices;
    std::vector<Card> epicBuffChoices;
    std::vector<Card> legendCardChoices;

    void ProcessPlayerTurn();
    void ProcessMonsterTurn();
    void ProcessCardSelectPhase();
    void ProcessBuffSelectPhase();
    void InitNextLevel();

    void GenerateCardChoices();
    void GenerateEpicBuffChoices();
    void GenerateLegendCardChoices();

public:
    BattleManager(Player* p, monster* m,UI* u);
    ~BattleManager();
    void Update(); 
    void Draw();
    int GetCurrentLevel() const { return currentLevel; } 
    void EnterRewardPhase();
    bool IsMonsterDead() const;
};
#endif

//改UI出牌問題