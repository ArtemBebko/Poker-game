#pragma once


#include "CardsSource.h"
#include <vector>
#include <unordered_set>


/*Type*/
enum CardCombinationType 
{
    HighCardE = 1,
    PairE = 2,
    TwoPairE = 3,
    SetE = 4,
    StraightE = 5,
    FlushE = 6,
    FullHouseE = 7,
    KareE = 8,
    StraightFlushE = 9,
    FlushRoyalE = 10
};

/*Additional functions*/
inline bool IsPlayerHasThisCombination(const vector<Card>& combinationCards, const vector<Card>& playerCards)
{
    unordered_set<string> cards;

    for (const Card& combinationCard : combinationCards)
    {
        cards.insert(combinationCard.GetInfo().ToString());
    }

    for (const Card& playerCard : playerCards)
    {
        if (cards.count(playerCard.GetInfo().ToString()) > 0)
        {
            return true;
        }
    }
    return false;
}

/*Checker*/
class CardCombinationsChecker
{
    public:
        static bool IsCombinationPossible(const vector<Card>& cards, const int neededCardsCount);
};

/*Model*/
class CardCombinationModel
{
    private:
        CardCombinationType _type;
        vector<Card> _cards;
        string _name;

    public:
        CardCombinationModel(const CardCombinationType type, const string name) : _type(type), _name(name) {}
        const string GetName() const;
        const CardCombinationType GetType() const;
        const vector<Card>& GetCards() const;
        void AddNewCard(const Card& card);
        void ClearCards();
};

/*Info*/
class CardCombinationInfo
{
    private:
        const CardCombinationModel& _model;

    public:
        CardCombinationInfo(const CardCombinationModel& model) : _model(model) {}
        const CardCombinationType GetType() const;
        const int GetStrength() const;
        const string GetName() const;
        const string ToString() const;
};

/*Controller*/
class CardCombinationController
{
    private:
        CardCombinationModel& _model;

    public:
        CardCombinationController(CardCombinationModel& model) : _model(model) {}
        void ClearCollectedCards();
};


/*Class*/
class CardCombination 
{
    private:
        CardCombinationInfo _info;
    protected:
        CardCombinationModel Model;
        CardCombinationController Controller;

    public:
        CardCombination(const CardCombinationType type, const string name) : Model(type, name), _info(Model), Controller(Model)
        {
            //cout << name << " created!" << endl;
        }
        ~CardCombination()
        {
            //cout << _info.GetName() << " deleted!" << endl;
        }

        virtual bool TryToBeCollectedIn(const vector<Card>& cardsOnDeck, const vector<Card>& playerCards);
        const CardCombinationInfo& GetInfo() const;
};

/*Childrens*/
class HighCard : public CardCombination 
{
    public:
        HighCard(const CardCombinationType type, const string name) : CardCombination(type,name) {}
        bool TryToBeCollectedIn(const vector<Card>& cardsOnDeck, const vector<Card>& playerCards) override;
};

class Pair : public CardCombination 
{
    public:
        Pair(const CardCombinationType type, const string name) : CardCombination(type, name) {}
        bool TryToBeCollectedIn(const vector<Card>& cardsOnDeck, const vector<Card>& playerCards) override;
};

class TwoPair : public CardCombination 
{
    public:
        TwoPair(const CardCombinationType type, const string name) : CardCombination(type, name) {}
        bool TryToBeCollectedIn(const vector<Card>& cardsOnDeck, const vector<Card>& playerCards) override;
};

class Set : public CardCombination 
{
    public:
        Set(const CardCombinationType type, const string name) : CardCombination(type, name) {}
        bool TryToBeCollectedIn(const vector<Card>& cardsOnDeck, const vector<Card>& playerCards) override;
};

class Straight : public CardCombination 
{
    public:
        Straight(const CardCombinationType type, const string name) : CardCombination(type, name) {}
        bool TryToBeCollectedIn(const vector<Card>& cardsOnDeck, const vector<Card>& playerCards) override;
};

class Flush : public CardCombination 
{
    public:
        Flush(const CardCombinationType type, const string name) : CardCombination(type, name) {}
        bool TryToBeCollectedIn(const vector<Card>& cardsOnDeck, const vector<Card>& playerCards) override;
};

class FullHouse : public CardCombination 
{
    public:
        FullHouse(const CardCombinationType type, const string name) : CardCombination(type, name) {}
        bool TryToBeCollectedIn(const vector<Card>& cardsOnDeck, const vector<Card>& playerCards) override;
};

class Kare : public CardCombination 
{
    public:
        Kare(const CardCombinationType type, const string name) : CardCombination(type, name) {}
        bool TryToBeCollectedIn(const vector<Card>& cardsOnDeck, const vector<Card>& playerCards) override;
};

class StraightFlush : public CardCombination 
{
    public:
        StraightFlush(const CardCombinationType type, const string name) : CardCombination(type, name) {}
        bool TryToBeCollectedIn(const vector<Card>& cardsOnDeck, const vector<Card>& playerCards) override;
};

class FlushRoyal : public CardCombination 
{
    public:
        FlushRoyal(const CardCombinationType type, const string name) : CardCombination(type, name) {}
        bool TryToBeCollectedIn(const vector<Card>& cardsOnDeck, const vector<Card>& playerCards) override;
};