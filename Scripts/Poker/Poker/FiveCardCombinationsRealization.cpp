#include "CardCombinationsSource.h"


/*Straight =========================================================================================================================================================================*/
/*Filling*/
void FillStraightCardArrays(const vector<Card>& allCards, Card(&cardsArray)[CARD_RANKS_COUNT][CARD_SUITS_COUNT], int(&ranksArray)[CARD_RANKS_COUNT])
{
    for (const Card& card : allCards)
    {
        int rank = card.GetInfo().GetRank();
        cardsArray[rank - 1][ranksArray[rank - 1]] = card;
        ranksArray[rank - 1]++;
    }
}

/*Collecting*/
bool TryCollectStraight(int(&ranksArray)[CARD_RANKS_COUNT], Card(&cardsArray)[CARD_RANKS_COUNT][CARD_SUITS_COUNT], CardCombinationModel& combinationModel, const vector<Card>& playerCards, CardCombinationController& Controller)
{
    int sequenceSize = 0;

    for (int rank = CARD_RANKS_COUNT - 1; rank >= 0; rank--)
    {
        if (ranksArray[rank] > 0)
        {
            sequenceSize++;
            combinationModel.AddNewCard(cardsArray[rank][0]);
        }
        else
        {
            if (sequenceSize >= 5 && IsPlayerHasThisCombination(combinationModel.GetCards(), playerCards))
            {
                return true;
            }
            else
            {
                sequenceSize = 0;
                Controller.ClearCollectedCards();
            }
        }
    }
    return false;
}

/*Origin*/
bool Straight::TryToBeCollectedIn(const vector<Card>& cardsOnDeck, const vector<Card>& playerCards)
{
    vector<Card> allCards = playerCards;
    allCards.insert(allCards.end(), cardsOnDeck.begin(), cardsOnDeck.end());

    if (!CardCombinationsChecker::IsCombinationPossible(allCards, 5))
    {
        return false;
    }
    else
    {
        Controller.ClearCollectedCards();

        Card cardsArray[CARD_RANKS_COUNT][CARD_SUITS_COUNT] = {};
        int ranksArray[CARD_RANKS_COUNT] = { 0 };

        FillStraightCardArrays(allCards, cardsArray, ranksArray);
        return TryCollectStraight(ranksArray, cardsArray, Model, playerCards, Controller);
    }
}


/*Flush ============================================================================================================================================================================*/
/*Filling*/
void FillFlushCardArrays(const vector<Card>& allCards, Card(&cardsArray)[CARD_SUITS_COUNT][CARD_RANKS_COUNT], int(&suitsArray)[CARD_SUITS_COUNT])
{
    for (const Card& card : allCards)
    {
        int suit = (int)card.GetInfo().GetSuit();
        cardsArray[suit - 1][suitsArray[suit - 1]] = card;
        suitsArray[suit - 1]++;
    }
}

/*Collecting*/
bool TryCollectFlush(int(&suitsArray)[CARD_SUITS_COUNT], Card(&cardsArray)[CARD_SUITS_COUNT][CARD_RANKS_COUNT], CardCombinationModel& model, const vector<Card>& playerCards)
{
    for (int suit = CARD_SUITS_COUNT - 1; suit >= 0; suit--)
    {
        if (suitsArray[suit] >= 5)
        {
            for (int i = 0; i < suitsArray[suit]; i++)
            {
                model.AddNewCard(cardsArray[suit][i]);
            }

            if (IsPlayerHasThisCombination(model.GetCards(), playerCards))
            {
                return true;
            }
        }
    }
    return false;
}

/*Origin*/
bool Flush::TryToBeCollectedIn(const vector<Card>& cardsOnDeck, const vector<Card>& playerCards)
{
    vector<Card> allCards = playerCards;
    allCards.insert(allCards.end(), cardsOnDeck.begin(), cardsOnDeck.end());

    if (!CardCombinationsChecker::IsCombinationPossible(allCards, 5))
    {
        return false;
    }
    else
    {
        Controller.ClearCollectedCards();

        Card cardsArray[CARD_SUITS_COUNT][CARD_RANKS_COUNT] = {};
        int suitsArray[CARD_SUITS_COUNT] = { 0 };
        
        FillFlushCardArrays(allCards, cardsArray, suitsArray);
        return TryCollectFlush(suitsArray, cardsArray, Model, playerCards);
    }
}


/*StraightFlush ====================================================================================================================================================================*/
/*Filling*/
void FillStraightFlushCardArrays(const vector<Card>& allCards, Card(&cardsArray)[CARD_SUITS_COUNT][CARD_RANKS_COUNT], int(&suitsArray)[CARD_SUITS_COUNT])
{
    for (const Card& card : allCards)
    {
        int suit = card.GetInfo().GetSuit();
        int rank = card.GetInfo().GetRank();
        cardsArray[suit - 1][rank - 1] = card;
        suitsArray[suit - 1]++;
    }
}

/*Collecting*/
bool TryCollectStraightFlush(int(&suitsArray)[CARD_SUITS_COUNT], Card(&cardsArray)[CARD_SUITS_COUNT][CARD_RANKS_COUNT], CardCombinationModel& model, const vector<Card>& playerCards)
{
    for (int suit = 0; suit < CARD_SUITS_COUNT; suit++)
    {
        if (suitsArray[suit] >= 5)
        {
            int sequenceSize = 0;
            vector<Card> tempCardsArray;

            for (int rank = CARD_RANKS_COUNT - 1; rank >= 0; rank--)
            {
                if (cardsArray[suit][rank].GetInfo().GetRank() == rank + 1)
                {
                    sequenceSize++;
                    tempCardsArray.push_back(cardsArray[suit][rank]);
                }
                else
                {
                    if (sequenceSize >= 5 && IsPlayerHasThisCombination(tempCardsArray, playerCards))
                    {
                        for (const Card& card : tempCardsArray)
                        {
                            model.AddNewCard(card);
                        }
                        return true;
                    }

                    sequenceSize = 0;
                    tempCardsArray.clear();
                }
            }

            if (sequenceSize >= 5)
            {
                for (const Card& card : tempCardsArray)
                {
                    model.AddNewCard(card);
                }
                return true;
            }
        }
    }
    return false;
}

/*Origin*/
bool StraightFlush::TryToBeCollectedIn(const vector<Card>& cardsOnDeck, const vector<Card>& playerCards)
{
    vector<Card> allCards = playerCards;
    allCards.insert(allCards.end(), cardsOnDeck.begin(), cardsOnDeck.end());

    if (!CardCombinationsChecker::IsCombinationPossible(allCards, 5))
    {
        return false;
    }
    else
    {
        Controller.ClearCollectedCards();

        Card cardsArray[CARD_SUITS_COUNT][CARD_RANKS_COUNT] = {};
        int suitsArray[CARD_SUITS_COUNT] = { 0 };
        
        FillStraightFlushCardArrays(allCards, cardsArray, suitsArray);
        return TryCollectStraightFlush(suitsArray, cardsArray, Model, playerCards);
    }
}


/*FlushRoyal =======================================================================================================================================================================*/
/*Collecting*/
bool TryCollectFlushRoyal(int(&suitsArray)[CARD_SUITS_COUNT], Card(&cardsArray)[CARD_SUITS_COUNT][CARD_RANKS_COUNT], CardCombinationModel& model, const vector<Card>& playerCards)
{
    for (int suit = 0; suit < CARD_SUITS_COUNT; suit++)
    {
        if (suitsArray[suit] >= 5)
        {
            bool isHasTen = cardsArray[suit][(int)CardRank::Ten - 1].GetInfo().GetRank() == (int)CardRank::Ten;
            bool isHasValet = cardsArray[suit][(int)CardRank::Valet - 1].GetInfo().GetRank() == (int)CardRank::Valet;
            bool isHasQueen = cardsArray[suit][(int)CardRank::Queen - 1].GetInfo().GetRank() == (int)CardRank::Queen;
            bool isHasKing = cardsArray[suit][(int)CardRank::King - 1].GetInfo().GetRank() == (int)CardRank::King;
            bool isHasAce = cardsArray[suit][(int)CardRank::Ace - 1].GetInfo().GetRank() == (int)CardRank::Ace;

            bool isFlushRoyalPresented = isHasTen && isHasValet && isHasQueen && isHasKing && isHasAce;

            if (isFlushRoyalPresented == true)
            {
                for (int rank = 9; rank < CARD_RANKS_COUNT; rank++)
                {
                    model.AddNewCard(cardsArray[suit][rank]);
                }

                if (IsPlayerHasThisCombination(model.GetCards(), playerCards))
                {
                    return true;
                }
            }
        }
    }
    return false;
}

/*Origin*/
bool FlushRoyal::TryToBeCollectedIn(const vector<Card>& cardsOnDeck, const vector<Card>& playerCards)
{
    vector<Card> allCards = playerCards;
    allCards.insert(allCards.end(), cardsOnDeck.begin(), cardsOnDeck.end());

    if (!CardCombinationsChecker::IsCombinationPossible(allCards, 5))
    {
        return false;
    }
    else
    {
        Controller.ClearCollectedCards();

        Card cardsArray[CARD_SUITS_COUNT][CARD_RANKS_COUNT] = {};
        int suitsArray[CARD_SUITS_COUNT] = { 0 };

        FillStraightFlushCardArrays(allCards, cardsArray, suitsArray);
        return TryCollectFlushRoyal(suitsArray, cardsArray, Model, playerCards);
    }
}