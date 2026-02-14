#include "CardsSource.h"


/*Additional functions =============================================================================================================================================================*/
const string ConvertCardSuitToString(CardSuit suit)
{
    string names[] = { "Heart", "Diamond", "Club", "Spade" };
    return names[((int)suit) - 1];
}

const string ConvertCardRankToString(CardRank rank)
{
    string ranks[] = { "2", "3", "4", "5", "6", "7", "8", "9", "10", "11", "12", "13", "14" };
    return ranks[(((int)rank)- 1)-1];
}

/*Model =============================================================================================================================================================================*/
const CardRank CardModel::GetCardRank() const
{
    return _rank;
}

const CardSuit CardModel::GetCardSuit() const
{
    return _suit;
}

/*Info =============================================================================================================================================================================*/
const int CardInfo::GetRank() const 
{
    return (int)_model.GetCardRank();
}

const CardSuit CardInfo::GetSuit() const
{
    return _model.GetCardSuit();
}

const string CardInfo::ToString() const
{
    return ConvertCardRankToString(_model.GetCardRank()) + " of " + ConvertCardSuitToString(_model.GetCardSuit());
}

/*Class ============================================================================================================================================================================*/
const CardInfo& Card::GetInfo() const
{
    return _info;
}