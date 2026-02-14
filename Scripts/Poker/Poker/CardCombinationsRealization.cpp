#include "CardCombinationsSource.h"


/*Model =============================================================================================================================================================================*/
const string CardCombinationModel::GetName() const
{
    return _name;
}

const vector<Card>& CardCombinationModel::GetCards() const
{
    return _cards;
}

const CardCombinationType CardCombinationModel::GetType() const
{
    return _type;
}

void CardCombinationModel::AddNewCard(const Card& card)
{
    _cards.push_back(card);
}

void CardCombinationModel::ClearCards()
{
    _cards.clear();
}


/*Info =============================================================================================================================================================================*/
const CardCombinationType CardCombinationInfo:: GetType() const
{
	return _model.GetType();
}

const string CardCombinationInfo::GetName() const
{
    return _model.GetName();
}

const int CardCombinationInfo::GetStrength() const
{
    int cardRanksCum = 0;

    for (const Card& card : _model.GetCards())
    {
        cardRanksCum += card.GetInfo().GetRank();
    }

    return cardRanksCum;
}

const string CardCombinationInfo::ToString() const
{
    string result;
    result = _model.GetName() + " collected : ";

    for (const Card& card : _model.GetCards())
    {
        result += card.GetInfo().ToString() + " , ";
    }

    if (!result.empty())
    {
        result.pop_back(); 
        result.pop_back(); 
    }

    return result;
}

/*Controller =======================================================================================================================================================================*/
void CardCombinationController::ClearCollectedCards()
{
    if (!_model.GetCards().empty())
    {
        _model.ClearCards();
    }
}

/*Class ===========================================================================================================================================================================*/
bool CardCombination::TryToBeCollectedIn(const vector<Card>& cardsOnDeck, const vector<Card>& playerCards)
{
	return false;
}

const CardCombinationInfo& CardCombination::GetInfo() const
{
    return _info;
}

/*Checker ===========================================================================================================================================================================*/
bool CardCombinationsChecker::IsCombinationPossible(const vector<Card>&cards, const int neededCardsCount)
{
    if (!cards.empty())
    {
        return cards.size() >= neededCardsCount;
    }
    else
    {
        return false;
    }
}