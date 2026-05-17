#include "UI.h"
#include <string>
UI::UI():currentMenuState(0) {}
UI::~UI() {
    UnloadResources();
}
void UI::LoadResources(){
    for(int i=0;i<=12;++i){
        CardID id = static_cast<CardID>(i);
        std::string fullPath = texturePath + std::to_string(i) + ".png";

        cardTextures[id] = LoadTexture(fullPath.c_str());
        if (cardTextures[id].id == 0) {
            TraceLog(LOG_ERROR, "Failed to load card texture: %s", fullPath.c_str());
        }
    }//i<卡數
    warriorTexture = LoadTexture("resources/warrior.png");
    backgroundTexture = LoadTexture("resources/battle_bg.png");


}  
void UI::UnloadResources() {
    for (auto& pair : cardTextures) {
        UnloadTexture(pair.second);
    }
    cardTextures.clear();
    UnloadTexture(warriorTexture);
    UnloadTexture(backgroundTexture);
}
void UI::DrawStartMenu(){
    ClearBackground(BLACK);
    DrawText("DUNGEON CARD BATTLE", 350, 200, 50, RAYWHITE);

    Rectangle startBtn = { 540, 400, 200, 60 };
    DrawRectangleRec(startBtn, MAROON);
    DrawText("START GAME", 570, 420, 20, RAYWHITE);
    if (CheckCollisionPointRec(GetMousePosition(), startBtn)) {
        DrawRectangleLinesEx(startBtn, 3, GOLD);
    }
}

void UI::DrawCharacterSelect(){
    ClearBackground(DARKGRAY);
    DrawText("SELECT YOUR CHARACTER", 400, 100, 30, RAYWHITE);

    Rectangle warriorBox = { 540, 200, 200, 350 };
    DrawRectangleRec(warriorBox, GRAY);
    
    // 繪製戰士圖 (假設原圖較大，縮放 0.5f)
    Vector2 warriorPos = { 560, 220 };
    DrawTextureEx(warriorTexture, warriorPos, 0.0f, 0.5f, WHITE);
    
    DrawText("WARRIOR", 595, 480, 20, GOLD);

    if (CheckCollisionPointRec(GetMousePosition(), warriorBox)) {
        DrawRectangleLinesEx(warriorBox, 4, SKYBLUE);
    }
}
void UI::DrawBattleState(Player* p, monster* m, int level){
    DrawTexture(backgroundTexture, 0, 0, WHITE);
    // 關卡資訊
    DrawText(TextFormat("LEVEL: %d", level), 20, 20, 25, YELLOW);

    // 玩家狀態 (左下)
    DrawRectangle(50, 620, 300, 25, BLACK);
    DrawRectangle(50, 620, (int)(300 * ((float)p->HP / p->maxHP)), 25, GREEN);
    DrawText(TextFormat("HP: %d/%d", p->HP, p->maxHP), 60, 625, 18, WHITE);
    DrawText(TextFormat("DEF: %d", p->DEF), 50, 590, 20, SKYBLUE);
    DrawText(TextFormat("ATK: %d",p->ATK),50, 545, 20, RED);
    warrior* w = dynamic_cast<warrior*>(p);
    if(w!=nullptr) {
        DrawText(TextFormat("COIN: %d", w->getCoin()), 50, 500, 20, GOLD);
        DrawText(TextFormat("COMBO: %d", w->getCombo()), 50, 455, 20, GOLD);
    }
    // 怪物狀態 (右上)
    DrawRectangle(930, 80, 300, 25, BLACK);
    DrawRectangle(930, 80, (int)(300 * ((float)m->HP / m->maxHP)), 25, RED);
    DrawText(TextFormat("%s HP: %d/%d", m->name.c_str(), m->HP, m->maxHP), 940, 85, 18, WHITE);

    // 結束回合按鈕
    Rectangle endTurnBtn = { 1100, 620, 150, 50 };
    DrawRectangleRec(endTurnBtn, DARKBLUE);
    DrawText("END TURN", 1130, 635, 18, WHITE);
    if (CheckCollisionPointRec(GetMousePosition(), endTurnBtn)) DrawRectangleLinesEx(endTurnBtn, 2, WHITE);
}
void UI::DrawPlayerHand(const std::vector<Card>& hand){
    const float baseWidth = 1056.0f; 
    float scale = 0.22f;             
    float spacing = 190.0f;          
    float cardFinalWidth = baseWidth * scale;

    float totalWidth = ((hand.size() - 1) * spacing) + cardFinalWidth;
    float startX = (GetScreenWidth() - totalWidth) / 2.0f;
    for (int i = 0; i < hand.size(); i++) {
        // 手牌放在下方
        Vector2 pos = { startX + i * spacing, 400.0f };
        DrawCardImage(hand[i].id, pos, 0.22f);
    }
}
void UI::DrawCardChoices(const std::vector<Card>& choices){
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.6f));
    DrawText("CHOOSE A NEW CARD", 480, 180, 30, GOLD);

    float startX = GetScreenWidth() / 2.0f - (choices.size() * 220.0f) / 2.0f;
    for (int i = 0; i < choices.size(); i++) {
        // 獎勵選牌放在畫面中央
        Vector2 pos = { startX + i * 220.0f, 250.0f };
        DrawCardImage(choices[i].id, pos, 0.25f);
    }
}
void UI::DrawGameOverScreen(){
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(MAROON, 0.8f));
    DrawText("GAME OVER", 500, 300, 60, WHITE);
    DrawText("Your journey ends here...", 520, 380, 20, GRAY);
}
void UI::DrawVictoryScreen(){
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.8f));
    DrawText("DEMO COMPLETED!", 400, 300, 50, GOLD);
    DrawText("Congratulations, Hero!", 520, 380, 20, RAYWHITE);
}

bool UI::IsStartButtonClicked(){
    Rectangle btn = { 540, 400, 200, 60 };
    return CheckCollisionPointRec(GetMousePosition(), btn) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON);
}
bool UI::IsWarriorSelected() {
    Rectangle warriorBox = { 540, 200, 200, 350 };
    
    // 偵測滑鼠是否點擊了戰士框框
    if (CheckCollisionPointRec(GetMousePosition(), warriorBox) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        
        selectedClass = ClassType::WARRIOR; 
        
        return true;
    }
    return false;
}
bool UI::IsEndTurnButtonClicked(){
    Rectangle btn = { 1100, 620, 150, 50 };
    return CheckCollisionPointRec(GetMousePosition(), btn) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON);
}

void UI::DrawCardImage(CardID id, Vector2 position, float scale){
    if (cardTextures.count(id)) {
        DrawTextureEx(cardTextures[id], position, 0.0f, scale, WHITE);
    }
}

int UI::GetClickedCardIndex(const std::vector<Card>& cards, bool isReward) {
    if (!IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) return -1;

    Vector2 mousePos = GetMousePosition();
    
    
    const float baseWidth = 150.0f;
    const float baseHeight = 220.0f;
    float scale = isReward ? 1.2f : 0.8f;
    float currentSpacing = isReward ? 220.0f : 170.0f;
    
    float cardFinalWidth = baseWidth * scale;
    float cardFinalHeight = baseHeight * scale;

    
    float totalContentWidth = ((cards.size() - 1) * currentSpacing) + cardFinalWidth;
    
    float startX = (GetScreenWidth() - totalContentWidth) / 2.0f;
    float startY = isReward ? 250.0f : 400.0f;

    // 額外判定範圍
    float padding = 20.0f; 

    for (int i = 0; i < cards.size(); i++) {
        float cardX = startX + (i * currentSpacing);

        Rectangle cardRect = { 
            cardX - (padding / 2.0f), 
            startY - (padding / 2.0f), 
            cardFinalWidth + padding, 
            cardFinalHeight + padding 
        };

        // 除錯用：畫出判定框
        DrawRectangleLinesEx(cardRect, 2, GREEN);

        if (CheckCollisionPointRec(mousePos, cardRect)) {
            return i;
        }
    }
    return -1;
}