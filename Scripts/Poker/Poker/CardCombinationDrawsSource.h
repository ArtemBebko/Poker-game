#pragma once


#include <vector>
#include "CardsSource.h"


/*Type*/
enum CardCombinationDrawType
{
    StraightDrawE = 1,
    FlushDrawE = 2,
    StraightFlushDrawE = 3,
    FlushRoyalDrawE = 4
};

/*Model*/
class CardCombinationDrawModel
{
    private:
        CardCombinationDrawType _type;
        string _name;

    public:
        CardCombinationDrawModel(const CardCombinationDrawType type, const string name) : _type(type), _name(name) {}
        const CardCombinationDrawType GetType() const;
        const string GetName() const;
};

/*Info*/
class CardCombinationDrawInfo
{
    private:
        CardCombinationDrawModel _model;

    public:
        CardCombinationDrawInfo(const CardCombinationDrawModel& model) : _model(model) {}
        const int GetType() const;
        const string GetName() const;
};

/*Class*/
class CardCombinationDraw
{
    private:
        CardCombinationDrawModel _model;
        CardCombinationDrawInfo _info;

    public:
        CardCombinationDraw(const CardCombinationDrawType type, const string name) : _model(type, name), _info(_model) 
        {
            //cout << name << " created!" << endl;
        }

        ~CardCombinationDraw()
        {
            //cout << _info.GetName() << " deleted!" << endl;
        }

        virtual bool IsPresentedIn(const vector<Card>& cardsOnDeck, const vector<Card>& playerCards);
        const CardCombinationDrawInfo& GetInfo() const;
};

/*Childrens*/
class StraightDraw : public CardCombinationDraw
{
    public:
        StraightDraw(const CardCombinationDrawType type, const string name) : CardCombinationDraw(type,name) {}
        virtual bool IsPresentedIn(const vector<Card>& cardsOnDeck, const vector<Card>& playerCards);
};

class FlushDraw : public CardCombinationDraw
{
    public:
        FlushDraw(const CardCombinationDrawType type, const string name) : CardCombinationDraw(type, name) {}
        virtual bool IsPresentedIn(const vector<Card>& cardsOnDeck, const vector<Card>& playerCards);
};

class StraightFlushDraw : public CardCombinationDraw
{
    public:
        StraightFlushDraw(const CardCombinationDrawType type, const string name) : CardCombinationDraw(type, name) {}
        virtual bool IsPresentedIn(const vector<Card>& cardsOnDeck, const vector<Card>& playerCards);
};

class FlushRoyalDraw : public CardCombinationDraw
{
    public:
        FlushRoyalDraw(const CardCombinationDrawType type, const string name) : CardCombinationDraw(type, name) {}
        virtual bool IsPresentedIn(const vector<Card>& cardsOnDeck, const vector<Card>& playerCards);
};