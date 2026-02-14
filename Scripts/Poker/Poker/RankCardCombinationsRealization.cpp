#include "CardCombinationsSource.h"


/*Additional functions =============================================================================================================================================================*/
void InitializeCardsArray(const vector<Card>& allCards, Card(*pointerCardsArray)[CARD_SUITS_COUNT], int* pointerRanks)
{
    for (const Card& card : allCards)
    {
        int rank = card.GetInfo().GetRank();
        pointerCardsArray[rank-1][pointerRanks[rank-1]] = card;
        pointerRanks[rank-1]++;
    }
}

bool TryToCollectCardsByRank(const int pointerRanks[CARD_RANKS_COUNT], Card(*pointerCardsArray)[CARD_SUITS_COUNT], const int neededCardsCount, CardCombinationModel& model, const int neededCollectionsCount)
{
    int collectionsCount = 0;

    for (int rank = CARD_RANKS_COUNT - 1; rank >= 0; rank--)
    {
        if (pointerRanks[rank] >= neededCardsCount)
        {
            collectionsCount++;

            for (int i = 0; i < neededCardsCount; ++i)
            {
                model.AddNewCard(pointerCardsArray[rank][i]);
            }

            if (collectionsCount == neededCollectionsCount)
            {
                return true;
            }
        }
    }
    return false;
}

/*HighCard =========================================================================================================================================================================*/
bool HighCard::TryToBeCollectedIn(const vector<Card>& cardsOnDeck, const vector<Card>& playerCards)
{
    Controller.ClearCollectedCards();

    Card maxCard(CardRank::Two, CardSuit::Spade);

    for (const Card& card : playerCards)
    {
        if (card.GetInfo().GetRank() >= maxCard.GetInfo().GetRank())
        {
            maxCard = card;
        }
    }

    Model.AddNewCard(maxCard);
    return true;
}

/*Pair =============================================================================================================================================================================*/
bool Pair::TryToBeCollectedIn(const vector<Card>& cardsOnDeck, const vector<Card>& playerCards)
{
    vector<Card> allCards = playerCards;
    allCards.insert(allCards.end(), cardsOnDeck.begin(), cardsOnDeck.end());

    Controller.ClearCollectedCards();

    Card cardsArray[CARD_RANKS_COUNT][CARD_SUITS_COUNT] = {};
    int ranksArray[CARD_RANKS_COUNT] = { 0 };

    InitializeCardsArray(allCards, cardsArray, ranksArray);
    return TryToCollectCardsByRank(ranksArray, cardsArray, 2, Model, 1) && IsPlayerHasThisCombination(Model.GetCards(), playerCards);
}

/*TwoPair ==========================================================================================================================================================================*/
bool TwoPair::TryToBeCollectedIn(const vector<Card>& cardsOnDeck, const vector<Card>& playerCards)
{
    vector<Card> allCards = playerCards;
    allCards.insert(allCards.end(), cardsOnDeck.begin(), cardsOnDeck.end());

    if (!CardCombinationsChecker::IsCombinationPossible(allCards, 4))
    {
        return false;
    }
    else
    {
        Controller.ClearCollectedCards();

        Card cardsArray[CARD_RANKS_COUNT][CARD_SUITS_COUNT] = {};
        int ranksArray[CARD_RANKS_COUNT] = { 0 };

        InitializeCardsArray(allCards, cardsArray, ranksArray);
        return TryToCollectCardsByRank(ranksArray, cardsArray, 2, Model, 2) && IsPlayerHasThisCombination(Model.GetCards(), playerCards);
    }
}

/*Set ==============================================================================================================================================================================*/
bool Set::TryToBeCollectedIn(const vector<Card>& cardsOnDeck, const vector<Card>& playerCards)
{
    vector<Card> allCards = playerCards;
    allCards.insert(allCards.end(), cardsOnDeck.begin(), cardsOnDeck.end());

    if (!CardCombinationsChecker::IsCombinationPossible(allCards, 3))
    {
        return false;
    }
    else
    {
        Controller.ClearCollectedCards();

        Card cardsArray[CARD_RANKS_COUNT][CARD_SUITS_COUNT] = {};
        int ranksArray[CARD_RANKS_COUNT] = { 0 };

        InitializeCardsArray(allCards, cardsArray, ranksArray);
        return TryToCollectCardsByRank(ranksArray, cardsArray, 3, Model, 1) && IsPlayerHasThisCombination(Model.GetCards(), playerCards);
    }
}

/*Kare =============================================================================================================================================================================*/
bool Kare::TryToBeCollectedIn(const vector<Card>& cardsOnDeck, const vector<Card>& playerCards)
{
    vector<Card> allCards = playerCards;
    allCards.insert(allCards.end(), cardsOnDeck.begin(), cardsOnDeck.end());

    if (!CardCombinationsChecker::IsCombinationPossible(allCards, 4))
    {
        return false;
    }
    {
        Controller.ClearCollectedCards();

        Card cardsArray[CARD_RANKS_COUNT][CARD_SUITS_COUNT] = {};
        int ranksArray[CARD_RANKS_COUNT] = { 0 };

        InitializeCardsArray(allCards, cardsArray, ranksArray);
        return TryToCollectCardsByRank(ranksArray, cardsArray, 4, Model, 1) && IsPlayerHasThisCombination(Model.GetCards(), playerCards);
    }
}

/*FullHouse ========================================================================================================================================================================*/
bool FullHouse::TryToBeCollectedIn(const vector<Card>& cardsOnDeck, const vector<Card>& playerCards)
{
    vector<Card> allCards = playerCards;
    allCards.insert(allCards.end(), cardsOnDeck.begin(), cardsOnDeck.end());

    if (!CardCombinationsChecker::IsCombinationPossible(allCards, 5))
    {
        return false;
    }

    Controller.ClearCollectedCards();

    Card cardsArray[CARD_RANKS_COUNT][CARD_SUITS_COUNT] = {};
    int ranksArray[CARD_RANKS_COUNT] = { 0 };

    InitializeCardsArray(allCards, cardsArray, ranksArray);

    bool isPairFounded = false, isSetFounded = false;

    for (int rank = CARD_RANKS_COUNT - 1; rank >= 0; rank--)
    {
        if (ranksArray[rank] >= 3 && !isSetFounded)  
        {
            Model.AddNewCard(cardsArray[rank][0]);
            Model.AddNewCard(cardsArray[rank][1]);
            Model.AddNewCard(cardsArray[rank][2]);

            isSetFounded = true;
            continue;
        }

        if (ranksArray[rank] >= 2 && !isPairFounded)  
        {
            Model.AddNewCard(cardsArray[rank][0]);
            Model.AddNewCard(cardsArray[rank][1]);

            isPairFounded = true;
        }

        if (isSetFounded && isPairFounded && IsPlayerHasThisCombination(Model.GetCards(), playerCards))
        {
            return true;
        }
    }
    return false;
}