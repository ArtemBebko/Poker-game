#include "PokerComponentsSource.h"


void StartStage(PokerPlayersStack* players, const vector<Card>& cardsOnTable, const int& bank, const PokerStage& currentStage)
{
    PokerPlayersStack* playersWhoMustDoOneMoreAction = new PokerPlayersStack();
    PokerPlayersStackElement* currentElement = players->GetInfo().GetTop();
    PokerPlayer* lastNotFoldedPlayer = nullptr;
    int currentBet = 0;

    while (currentElement != nullptr)
    {
        PokerPlayer* currentPlayer = currentElement->player;

        currentPlayer->DoAction(lastNotFoldedPlayer, cardsOnTable, currentStage, bank);

        int playerBet = currentPlayer->GetMoney().GetInfo().GetBet();

        if (currentPlayer->GetInfo().GetAction() != PokerPlayerActionType::Fold)
        {
            lastNotFoldedPlayer = currentPlayer;
        }

        if (playerBet > currentBet)
        {
            currentBet = playerBet;

            playersWhoMustDoOneMoreAction->GetController().Clear();
            PokerPlayersStackElement* tempElement = players->GetInfo().GetTop();

            while (tempElement != nullptr)
            {
                if (tempElement->player != currentPlayer)
                {
                    playersWhoMustDoOneMoreAction->GetController().Push(tempElement->player);
                }
                tempElement = tempElement->next;
            }
        }

        currentElement = currentElement->next;

        if (playersWhoMustDoOneMoreAction->GetInfo().IsEmpty())
        {
            break;
        }
    }

    delete playersWhoMustDoOneMoreAction;
}

void PokerTable::StartGame()
{
    //Start
    _diller.GetDeck().GetController().ShuffleCards();
    _diller.GetDeck().GetController().GiveCardsFor(&_players);

    //PreFlop
    _diller.GetCardsOnTable().GetController().OpenCards(PokerStage::PreFlop);
    StartStage(&_players, _diller.GetCardsOnTable().GetInfo().GetCardsOnTable(), _diller.GetBank().GetInfo().GetMoney(), PokerStage::PreFlop);
    _diller.GetBank().GetController().GatherMoney(&_players);

    //Flop
    _diller.GetCardsOnTable().GetController().OpenCards(PokerStage::Flop);
    StartStage(&_players, _diller.GetCardsOnTable().GetInfo().GetCardsOnTable(), _diller.GetBank().GetInfo().GetMoney(), PokerStage::Flop);
    _diller.GetBank().GetController().GatherMoney(&_players);

    //Tern
    _diller.GetCardsOnTable().GetController().OpenCards(PokerStage::Tern);
    StartStage(&_players, _diller.GetCardsOnTable().GetInfo().GetCardsOnTable(), _diller.GetBank().GetInfo().GetMoney(), PokerStage::Tern);
    _diller.GetBank().GetController().GatherMoney(&_players);

    //River
    _diller.GetCardsOnTable().GetController().OpenCards(PokerStage::River);
    StartStage(&_players, _diller.GetCardsOnTable().GetInfo().GetCardsOnTable(), _diller.GetBank().GetInfo().GetMoney(), PokerStage::River);

    ChooseWinner();
}

void PokerTable::ChooseWinner()
{
    PokerPlayersStackElement* currentPlayer = _players.GetInfo().GetTop();
    PokerPlayersStackElement* winner = currentPlayer;

    while (currentPlayer != nullptr)
    {
        const CardCombination& winnerCombination = winner->player->GetCombinationsInfo().GetCombination();
        const CardCombination& currentPlayerCombination = currentPlayer->player->GetCombinationsInfo().GetCombination();

        if (winnerCombination.GetInfo().GetType() < currentPlayerCombination.GetInfo().GetType())
        {
            winner = currentPlayer;
        }
        if (winnerCombination.GetInfo().GetType() == currentPlayerCombination.GetInfo().GetType())
        {
            if (winnerCombination.GetInfo().GetStrength() < currentPlayerCombination.GetInfo().GetStrength())
            {
                winner = currentPlayer;
            }
        }
    }

    int money = _diller.GetBank().GetInfo().GetMoney();
    winner->player->GetMoney().GetController().AddWinningMoney(money);
}