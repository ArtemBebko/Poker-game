#include "CardCombinationDrawsSource.h"


/*Model ============================================================================================================================================================================*/
const CardCombinationDrawType CardCombinationDrawModel::GetType() const
{
	return _type;
}

const string CardCombinationDrawModel::GetName() const
{
	return _name;
}

/*Info ============================================================================================================================================================================*/
const int CardCombinationDrawInfo :: GetType() const
{
	return (int)_model.GetType();
}
const string CardCombinationDrawInfo::GetName() const
{
	return _model.GetName();
}

/*Class ============================================================================================================================================================================*/
const CardCombinationDrawInfo& CardCombinationDraw::GetInfo() const
{
	return _info;
}

bool CardCombinationDraw::IsPresentedIn(const vector<Card>& cardsOnDeck, const vector<Card>& playerCards)
{
	return false;
}