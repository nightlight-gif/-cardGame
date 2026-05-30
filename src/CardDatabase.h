#ifndef CARD_DATABASE_H
#define CARD_DATABASE_H
#include "Card.h"
#include <unordered_map>
#include <vector>
#include <string>
class CardDatabase{
    private:
    static std::unordered_map<CardID, Card> dictionary;
    public:
    static void initialize();
    static Card getCard(CardID id);
    
    // 驗證系統
    static bool validateAllCards(std::vector<std::string>& errors);
    static bool validateCard(const Card& card, std::vector<std::string>& errors);
};
#endif