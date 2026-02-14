#include "DillerSource.h"
#include <time.h>


/*Additional functions =============================================================================================================================================================*/
unsigned int GetRandomNumber(unsigned int min, unsigned int max)
{
    return min + (rand() % (max - min + 1));
}

/*CardsDeck =======================================================================================================================================================================*/
/*Model*/
vector<Card>& CardsDeckModel::GetCards()
{
    return _cards;
}

/*Controller*/
void CardsDeckController::ShuffleCards() 
{
    srand((unsigned int)time(NULL));
    int cardsSize = _model.GetCards().size();

    for (int i = cardsSize - 1; i > 0; i--)
    {
        int j = GetRandomNumber(0, i);
        swap(_model.GetCards()[i], _model.GetCards()[j]);
    }
}

void CardsDeckController::GiveCards(PokerPlayersStack* stack)
{
    if (stack->GetInfo().IsEmpty())
    {
        CardsDeckExceptionsInvoker::ThrowPlayersStackEmptyException();
        return;
    }

    //PokerPlayersStackElement* currentPlayer = stack->GetInfo().GetTop();
    shared_ptr<PokerPlayersStackElement> currentPlayer = stack->GetInfo().GetTop();

    while (currentPlayer)
    {
        PokerPlayer* player = currentPlayer->player;
        //shared_ptr<PokerPlayer> player = currentPlayer->player;
        vector<Card> cards;

        for (int i = 0; i < 2; ++i)
        {
            if (!_model.GetCards().empty())
            {
                cards.push_back(_model.GetCards().back());
                _model.GetCards().pop_back();
            }
        }

        if (player != nullptr)
        {
            player->GetCards().GetController().SetCards(cards);
        }
        else
        {
            CardsDeckExceptionsInvoker::ThrowPlayerEmptyException();
        }

        currentPlayer = currentPlayer->next;
    }
}

/*Exceptions invoker*/
void CardsDeckExceptionsInvoker::ThrowPlayersStackEmptyException()
{
    cout << "Players stack is empty!" << endl << endl;
}

void CardsDeckExceptionsInvoker::ThrowPlayerEmptyException()
{
    cout << "Cannot give cards for player because he is empty!" << endl;
}

/*Class*/
CardsDeckController& CardsDeck::GetController()
{
    return _controller;
}

/*Bank =============================================================================================================================================================================*/
/*Model*/
void BankModel::SetMoney(const int money)
{
    _money = money;
}

const int BankModel::GetMoney() const
{
    return _money;
}

/*Info*/
const int BankInfo::GetMoney() const
{
    return _model.GetMoney();
}

/*Controller*/
void BankController::GatherMoney(const PokerPlayersStack* stack)
{
    if (stack->GetInfo().IsEmpty())
    {
        BankExceptionsInvoker::ThrowPlayersStackEmptyException();
        return;
    }

    //const PokerPlayersStackElement* currentElement = stack->GetInfo().GetTop();
    shared_ptr<PokerPlayersStackElement> currentElement = stack->GetInfo().GetTop();

    while (currentElement != nullptr)
    {
        PokerPlayer* player = currentElement->player;
        //shared_ptr<PokerPlayer> player = currentElement->player;
        _model.SetMoney(_model.GetMoney() + player->GetMoney().GetInfo().GetBet());
        BankDebugger::ShowAddedBetFrom(*player);
        currentElement = currentElement->next;
    }

    BankDebugger::ShowBank(_model.GetMoney());
}

/*Exceptions invoker*/
void BankExceptionsInvoker::ThrowPlayersStackEmptyException()
{
    cout << "Players stack is empty" << endl << endl;
}

/*Debugger*/
void BankDebugger::ShowAddedBetFrom(PokerPlayer& player)
{
    cout << player.GetConfig().GetInfo().GetName() << " put bet : " << player.GetMoney().GetInfo().GetBet() << endl;
}

void BankDebugger::ShowBank(const int bank)
{
    cout << "Bank : " << bank << endl << endl;
}

/*Class*/
const BankInfo& Bank::GetInfo() const
{
    return _info;
}

BankController& Bank::GetController()
{
    return _controller;
}

/*Cards on table ===================================================================================================================================================================*/
/*Model*/
const vector<Card>& CardsOnTableModel::GetCards() const
{
    return _cardsOnTable;
}

void CardsOnTableModel::AddNewCard(const Card& card)
{
    _cardsOnTable.push_back(card);
}

/*Info*/
const vector<Card>& CardsOnTableInfo::GetCardsOnTable() const
{
    return _model.GetCards();
}

const Card& CardsOnTableInfo::GetLastCardOnTable() const
{
    return _model.GetCards().back();
}

/*Controller*/
void CardsOnTableController::OpenCards(const PokerStage stage)
{
    switch (stage)
    {
        case PokerStage::PreFlop:
            break;

        case PokerStage::Flop:
            for (int i = 0; i < 3; i++) 
            {
                _model.AddNewCard(_cardsDeckModel.GetCards().back());
                _cardsDeckModel.GetCards().pop_back();
            }
            break;

        default:
            _model.AddNewCard(_cardsDeckModel.GetCards().back());
            _cardsDeckModel.GetCards().pop_back();
            break;
    }

    CardsOnTableDebugger::ShowCardsOnTable(_model.GetCards());
}

/*Debugger*/
void CardsOnTableDebugger::ShowCardsOnTable(const vector<Card>& cardsOnTable)
{
    cout << "Cards on table : ";

    for (int i = 0; i < cardsOnTable.size(); i++)
    {
        cout << cardsOnTable[i].GetInfo().ToString() << " , ";
    }

    cout << endl << endl;
}

/*Class*/
const CardsOnTableInfo& CardsOnTable::GetInfo() const
{
    return _info;
}

CardsOnTableController& CardsOnTable::GetController()
{
    return _controller;
}

/*Diller ===========================================================================================================================================================================*/
CardsDeck& Diller::GetDeck()
{
    return _deck;
}

Bank& Diller::GetBank()
{
    return _bank;
}

CardsOnTable& Diller::GetCardsOnTable()
{
    return _cardsOTable;
}