#pragma once


using namespace std;


#include<iostream>
#include<string>


#define CARD_RANKS_COUNT 14
#define CARD_SUITS_COUNT 4


/*Suit*/
enum CardSuit 
{
    Heart = 1,
    Diamond = 2,
    Club = 3,
    Spade = 4,
};

/*Rank*/
enum CardRank 
{
    Two = 2,
    Three = 3,
    Four = 4,
    Five = 5,
    Six = 6,
    Seven = 7,
    Eight = 8,
    Nine = 9,
    Ten = 10,
    Valet = 11,
    Queen = 12,
    King = 13,
    Ace = 14
};

/*Model*/
class CardModel
{
    private:
        CardRank _rank;
        CardSuit _suit;

    public:
        CardModel(const CardRank rank, const CardSuit suit) : _rank(rank), _suit(suit) {}
        CardModel() : _rank(CardRank::Two), _suit(CardSuit::Club) {}
        const CardRank GetCardRank() const;
        const CardSuit GetCardSuit() const;
};

/*Info*/
class CardInfo
{
    private:
        CardModel _model;

    public:
        CardInfo(const CardModel& model) : _model(model) {}
        CardInfo() : _model() {}
        const int GetRank() const;
        const string ToString() const;
        const CardSuit GetSuit() const;
};

/*Class*/
class Card 
{
    private:
        CardModel _model;
        CardInfo _info;

    public:
        Card(const CardRank rank, const CardSuit suit) : _model(rank,suit), _info(_model) {}
        Card() : _model(), _info(_model) {}
        const CardInfo& GetInfo() const;
};