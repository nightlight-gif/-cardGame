#ifndef CARD_DATABASE_H
#define CARD_DATABASE_H
#include "Card.h"
#include <unordered_map>
class CardDatabase{
    private:
    static std::unordered_map<CardID, Card> dictionary;
    public:
    static void initialize();
    static Card getCard(CardID id);
};
#endif