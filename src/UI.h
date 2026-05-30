#ifndef UI_H
#define UI_H


#include "Card.h"
#include "UI.h"
#include "CardDatabase.h"
#include "monster.h" 
#include "Entity.h"   
#include <string>
#include <unordered_map>
#include <raylib.h>
#include <vector>

class UI {
private:
    int menuState;
    std::unordered_map<CardID, Texture2D> cardTextures;
    Texture2D warriorTexture;
    Texture2D backgroundTexture;
    Texture2D monsterTexture;

    const float cardWidth = 160.0f;
    const float cardHeight = 240.0f;
    const std::string texturePath = "resources/";
    
    // 0: Start, 1: CharSelect, 2: Battle
    int currentMenuState = 0; 
    ClassType selectedClass = ClassType::NONE;

public:
    UI();
    ~UI();

    void LoadResources();  
    void UnloadResources();

    //  繪製函式 
    void DrawStartMenu();
    void DrawCharacterSelect();
    void DrawBattleState(Player* p, monster* m, int level);
    void DrawPlayerHand(const std::vector<Card>& hand);
    void DrawCardChoices(const std::vector<Card>& choices);
    void DrawGameOverScreen();
    void DrawVictoryScreen();
    
    //  狀態偵測
    bool IsStartButtonClicked();
    bool IsWarriorSelected();
    bool IsEndTurnButtonClicked(); 

    void DrawCardImage(CardID id, Vector2 position, float scale = 1.0f);

    // 點擊邏輯
    int GetClickedCardIndex(const std::vector<Card>& cards, bool isReward);

    int GetMenuState() const { return currentMenuState; }
    void SetMenuState(int state) { currentMenuState = state; }
    ClassType GetSelectedClass() const { return selectedClass; }
    void SetSelectedClass(ClassType type) { selectedClass = type; }
};
//write from here. notice that pictures in resources must be connected.
#endif