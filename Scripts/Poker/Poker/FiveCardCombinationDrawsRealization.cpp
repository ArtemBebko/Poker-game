#include "CardCombinationDrawsSource.h"


/*Additional functions =============================================================================================================================================================*/
bool IsDrawPossible(const vector<Card>& cards, const int neededCardsCount)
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


/*StraightDraw =====================================================================================================================================================================*/
/*Additional functions*/
bool IsPlayerHasStraightDraw(const vector<Card>& playerCards, const bool ranksArray[])
{
    for (const Card& card : playerCards)
    {
        int rank = card.GetInfo().GetRank();

        if (ranksArray[rank - 1] == true)
        {
            return true;
        }
    }
    return false;
}

/*Filling*/
void FillStraightDrawArray(const vector<Card>& allCards, int(&ranksArray)[CARD_RANKS_COUNT])
{
    for (const Card& card : allCards)
    {
        int rank = card.GetInfo().GetRank();
        ranksArray[rank - 1]++;
    }
}

/*Presenting*/
bool TryPresentStraightDraw(const int (&ranksArray)[CARD_RANKS_COUNT], const vector<Card>& playerCards)
{
    bool checkedRanks[CARD_RANKS_COUNT] = { false };
    int sequenceSize = 0;
    int gapsCount = 1;
    bool isNumberWas = false;

    for (int rank = CARD_RANKS_COUNT - 1; rank >= 0; rank--)
    {
        if (ranksArray[rank] > 0)
        {
            checkedRanks[rank] = true;
            isNumberWas = true;
            sequenceSize++;

            if (sequenceSize == 4 && IsPlayerHasStraightDraw(playerCards, checkedRanks))
            {
                return true;
            }
        }
        else
        {
            if (gapsCount > 0 && isNumberWas == true)
            {
                gapsCount--;
            }
            else
            {
                sequenceSize = 0;
                gapsCount = 1;
            }
        }
    }
    return false;
}

/*Origin*/
bool StraightDraw::IsPresentedIn(const vector<Card>& cardsOnDeck, const vector<Card>& playerCards)
{
    vector<Card> allCards = playerCards;
    allCards.insert(allCards.end(), cardsOnDeck.begin(), cardsOnDeck.end());

    if (!IsDrawPossible(allCards, 4))
    {
        return false;
    }
    else
    {
        int ranksArray[CARD_RANKS_COUNT] = { 0 };

        FillStraightDrawArray(allCards, ranksArray);
        return TryPresentStraightDraw(ranksArray, playerCards);
    }
}


/*FlushDraw ========================================================================================================================================================================*/
/*Additional functions*/
bool IsPlayerHasFlushDraw(const int suit, const vector<Card>& playerCards)
{
    for (const Card& playerCard : playerCards)
    {
        if ((int)(playerCard.GetInfo().GetSuit()) == suit)
        {
            return true;
        }
    }
    return false;
}

/*Filling*/
void FillFlushDrawArray(const vector<Card>& allCards, int(&suitsArray)[CARD_SUITS_COUNT])
{
    for (const Card& card : allCards)
    {
        int suit = (int)card.GetInfo().GetSuit();
        suitsArray[suit - 1]++;
    }
}

/*Presenting*/
bool TryPresentFlushDraw(const int(&suitsArray)[CARD_SUITS_COUNT], const vector<Card>& playerCards)
{
    for (int suit = 0; suit < CARD_SUITS_COUNT; suit++)
    {
        if (suitsArray[suit] == 4)
        {
            if (IsPlayerHasFlushDraw(suit + 1, playerCards))
            {
                return true;
            }
        }
    }

    return false;
}

/*Origin*/
bool FlushDraw::IsPresentedIn(const vector<Card>& cardsOnDeck, const vector<Card>& playerCards)
{
    vector<Card> allCards = playerCards;
    allCards.insert(allCards.end(), cardsOnDeck.begin(), cardsOnDeck.end());

    if (!IsDrawPossible(allCards, 4))
    {
        return false;
    }
    else
    {
        int suitsArray[CARD_SUITS_COUNT] = { 0 };
        FillFlushDrawArray(allCards, suitsArray);
        return TryPresentFlushDraw(suitsArray, playerCards);
    }
}


/*StraightFlushDraw ================================================================================================================================================================*/
/*Additional functions*/
bool IsPlayerHasStraightFlushDraw(const bool checkedRanks[CARD_SUITS_COUNT][CARD_RANKS_COUNT], const vector<Card>& playerCards)
{
    for (const Card& playerCard : playerCards)
    {
        int rank = playerCard.GetInfo().GetRank();
        int suit = playerCard.GetInfo().GetSuit();

        if (checkedRanks[suit - 1][rank - 1] == true)
        {
            return true;
        }
    }
    return false;
}

/*Filling*/
void FillStraightFlushDrawArray(const vector<Card>& allCards, int(&suitRanks)[CARD_SUITS_COUNT][CARD_RANKS_COUNT])
{
    for (const Card& card : allCards)
    {
        int rank = card.GetInfo().GetRank();
        int suit = card.GetInfo().GetSuit();
        suitRanks[suit - 1][rank - 1]++;
    }
}

/*Presenting*/
bool TryPresentStraightFlushDraw(const int cardPropertiesArray[CARD_SUITS_COUNT][CARD_RANKS_COUNT], const vector<Card>& playerCards)
{
    bool checkedRanks[CARD_SUITS_COUNT][CARD_RANKS_COUNT] = { false };

    for (int suit = 0; suit < CARD_SUITS_COUNT; suit++)
    {
        int sequence = 0;
        int gapsCount = 1;
        bool isNumberWas = false;

        for (int rank = CARD_RANKS_COUNT - 1; rank > 0; rank--)
        {
            if (cardPropertiesArray[suit][rank] > 0)
            {
                checkedRanks[suit][rank] = true;
                sequence++;
                isNumberWas = true;

                if (sequence == 4 && IsPlayerHasStraightFlushDraw(checkedRanks, playerCards))
                {
                    return true;
                }
            }
            else
            {
                if (gapsCount > 0 && isNumberWas == true)
                {
                    gapsCount--;
                }
                else
                {
                    sequence = 0;
                    gapsCount = 1;
                }
            }
        }
    }
    return false;
}

/*Origin*/
bool StraightFlushDraw::IsPresentedIn(const vector<Card>& cardsOnDeck, const vector<Card>& playerCards)
{
    vector<Card> allCards = playerCards;
    allCards.insert(allCards.end(), cardsOnDeck.begin(), cardsOnDeck.end());

    if (!IsDrawPossible(allCards, 4))
    {
        return false;
    }
    else
    {
        int cardPropertiesArray[CARD_SUITS_COUNT][CARD_RANKS_COUNT] = { 0 };
        FillStraightFlushDrawArray(allCards, cardPropertiesArray);
        return TryPresentStraightFlushDraw(cardPropertiesArray,playerCards);
    }
}


/*FlushRoyalDraw ===================================================================================================================================================================*/
/*Additional functions*/
bool IsPlayerHasFlushRoyalDraw(const vector<Card>& playerCards, const int suit)
{
    for (const Card& playerCard : playerCards)
    {
        if (playerCard.GetInfo().GetRank() >= (int)CardRank::Ten && playerCard.GetInfo().GetSuit() == suit)
        {
            return true;
        }
    }
    return false;
}

/*Filling*/
void FillFlushRoyalDrawArray(const vector<Card>& allCards, int(&cardsPropertiesArray)[CARD_SUITS_COUNT][CARD_RANKS_COUNT])
{
    for (const Card& card : allCards)
    {
        int suit = (int)card.GetInfo().GetSuit();
        int rank = (int)card.GetInfo().GetRank();

        if (rank >= (int)CardRank::Ten && rank <= (int)CardRank::Ace)
        {
            cardsPropertiesArray[suit - 1][rank - 1]++;
        }
    }
}

/*Presenting*/
bool TryPresentFlushRoyalDraw(const int(&cardsPropertiesArray)[CARD_SUITS_COUNT][CARD_RANKS_COUNT], const vector<Card>& playerCards)
{
    const int flushRoyalRanks[] = { 10, 11, 12, 13, 14 };

    for (int suit = 0; suit < CARD_SUITS_COUNT; suit++)
    {
        int gapsCount = 0;

        for (int rank : flushRoyalRanks)
        {
            if (cardsPropertiesArray[suit][rank - 1] == 0)
            {
                gapsCount++;
            }
        }

        if (gapsCount <= 1 && IsPlayerHasFlushRoyalDraw(playerCards, suit+1))
        {
            return true;
        }
    }
    return false;
}

/*Origin*/
bool FlushRoyalDraw::IsPresentedIn(const vector<Card>& cardsOnDeck, const vector<Card>& playerCards)
{
    vector<Card> allCards = playerCards;
    allCards.insert(allCards.end(), cardsOnDeck.begin(), cardsOnDeck.end());

    if (!IsDrawPossible(allCards, 4))
    {
        return false;
    }
    else
    {
        int cardsPropertiesArray[CARD_SUITS_COUNT][CARD_RANKS_COUNT] = { 0 };
        FillFlushRoyalDrawArray(allCards, cardsPropertiesArray);
        return TryPresentFlushRoyalDraw(cardsPropertiesArray, playerCards);
    }    
}