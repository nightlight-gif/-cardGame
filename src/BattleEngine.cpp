#include "BattleEngine.h"
BattleEngine::BattleEngine(Player* p, monster* m) : player(p), currentMonster(m) {
}
void BattleEngine::ExecuteMonster(){
    currentMonster->ExecuteTurn(player);
}

void BattleEngine::EndPlayerTurn(){
    int damageToMonster = player->ATK;
    currentMonster->takeDamage(damageToMonster);
    if (currentMonster->isAlive) {
        ExecuteMonster();
    }
    player->ResetForNextTurn();
    currentMonster->ResetForNextTurn(player);
}
PlayResult BattleEngine::PlayCard(Card& card) {
    if (!player->PlayCardLogic(card)) {
        return PlayResult::FAILURE;
    }
    if (player->shouldForceEndTurn()) {
        return PlayResult::FORCED_END_TURN;
    }

    return PlayResult::SUCCESS;
}