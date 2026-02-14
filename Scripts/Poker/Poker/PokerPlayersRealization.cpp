#include "PokerPlayersSource.h"


/*Combinations ====================================================================================================================================================================*/
/*Cards model*/
const vector<Card>& PokerPlayerCardsModel::GetCards() const
{
    return _startCards;
}

void PokerPlayerCardsModel::AddNewCard(const Card& card)
{
    _startCards.push_back(card);
}

void PokerPlayerCardsModel::ClearCards()
{
    _startCards.clear();
}

/*Model*/
const shared_ptr<CardCombination>& PokerPlayerCombinationsModel::GetCombination() const
{
    return _currentCombination;
}

const shared_ptr<CardCombinationDraw>& PokerPlayerCombinationsModel::GetCombinationDraw() const
{
    return _currentCombinationDraw;
}

void PokerPlayerCombinationsModel::SetCombination(const shared_ptr<CardCombination>& combination)
{
    _currentCombination = combination;
}

void PokerPlayerCombinationsModel::SetCombinationDraw(const shared_ptr<CardCombinationDraw>& combinationDraw)
{
    _currentCombinationDraw = combinationDraw;
}


/*Info*/
const CardCombination& PokerPlayerCombinationsInfo::GetCombination() const
{
    return *(_model.GetCombination());
}

const CardCombinationDraw& PokerPlayerCombinationsInfo::GetCombinationDraw() const
{
    return *(_model.GetCombinationDraw());
}

/*Controller*/
void PokerPlayerCombinationsController::InitializeCurrentCombination(const vector<Card>& cardsOnDeck)
{
    //vector<CardCombination*> combinations =
    vector<shared_ptr<CardCombination>> combinations = 
    {
        /*new FlushRoyal(CardCombinationType::FlushRoyalE, "FlushRoyal"),
        new StraightFlush(CardCombinationType::StraightFlushE, "StraightFlush"),
        new Kare(CardCombinationType::KareE, "Kare"),
        new FullHouse(CardCombinationType::FullHouseE, "FullHouse"),
        new Flush(CardCombinationType::FlushE, "Flush"),
        new Straight(CardCombinationType::StraightE, "Straight"),
        new Set(CardCombinationType::SetE, "Set"),
        new TwoPair(CardCombinationType::TwoPairE, "TwoPair"),
        new Pair(CardCombinationType::PairE, "Pair"),
        new HighCard(CardCombinationType::HighCardE, "HighCard")*/
        make_shared <FlushRoyal>(CardCombinationType::FlushRoyalE, "FlushRoyal"),
        make_shared <StraightFlush>(CardCombinationType::StraightFlushE, "StraightFlush"),
        make_shared <Kare>(CardCombinationType::KareE, "Kare"),
        make_shared <FullHouse>(CardCombinationType::FullHouseE, "FullHouse"),
        make_shared <Flush>(CardCombinationType::FlushE, "Flush"),
        make_shared <Straight>(CardCombinationType::StraightE, "Straight"),
        make_shared <Set>(CardCombinationType::SetE, "Set"),
        make_shared <TwoPair>(CardCombinationType::TwoPairE, "TwoPair"),
        make_shared <Pair>(CardCombinationType::PairE, "Pair"),
        make_shared<HighCard>(CardCombinationType::HighCardE, "HighCard")
    };

    for (int  i = 0; i < combinations.size(); i++)
    {
        if (combinations[i]->TryToBeCollectedIn(cardsOnDeck, _playerCardsModel.GetCards()))
        {
            _model.SetCombination(combinations[i]);

            /*i++;
            for (int j = i; j < combinations.size(); j++)
            {
                cout << "Deleted combination : " << combinations[j]->GetInfo().GetName() << endl;
                delete combinations[j];
                combinations[j] = nullptr;
            }*/

            break;
        }
        /*else
        {
            cout << "Deleted combination : " << combinations[i]->GetInfo().GetName() << endl;
            delete combinations[i];
            combinations[i] = nullptr; 
        }*/
    }
}

void PokerPlayerCombinationsController::InitializeCurrentCombinationDraw(const vector<Card>& cardsOnDeck)
{
    //vector<CardCombinationDraw*> combinationDraws =
    vector<shared_ptr<CardCombinationDraw>> combinationDraws =
    {
        /*new FlushRoyalDraw(CardCombinationDrawType::FlushRoyalDrawE, "FlushRoyalDraw"),
        new StraightFlushDraw(CardCombinationDrawType::StraightFlushDrawE, "StraightFlushDraw"),
        new FlushDraw(CardCombinationDrawType::FlushDrawE, "FlushDraw"),
        new StraightDraw(CardCombinationDrawType::StraightDrawE, "StraightDraw")*/
        make_shared <FlushRoyalDraw>(CardCombinationDrawType::FlushRoyalDrawE, "FlushRoyalDraw"),
        make_shared <StraightFlushDraw>(CardCombinationDrawType::StraightFlushDrawE, "StraightFlushDraw"),
        make_shared <FlushDraw>(CardCombinationDrawType::FlushDrawE, "FlushDraw"),
        make_shared <StraightDraw>(CardCombinationDrawType::StraightDrawE, "StraightDraw")
    };

    for (int  i = 0; i < combinationDraws.size(); i++)
    {
        if (combinationDraws[i]->IsPresentedIn(cardsOnDeck, _playerCardsModel.GetCards()))
        {
            _model.SetCombinationDraw(combinationDraws[i]);

            /*i++;
            for (int j = i; j < combinationDraws.size(); j++)
            {
                cout << "Deleted combination draw : " << combinationDraws[i]->GetInfo().GetName() << endl;
                delete combinationDraws[j];
                combinationDraws[j] = nullptr;
            }
            */
            break;
        }
        /*else
        {
            cout << "Deleted combination draw : " << combinationDraws[i]->GetInfo().GetName() << endl;
            delete combinationDraws[i];
            combinationDraws[i] = nullptr;
        }*/
    }
}

void PokerPlayerCombinationsController::ResetCombination()
{
    //delete _model.CurrentCombination;
    //_model.CurrentCombination = nullptr;
}

void PokerPlayerCombinationsController::ResetCombinationDraw()
{
    //delete _model.CurrentCombinationDraw;
    //_model.CurrentCombinationDraw = nullptr;
}

/*Class*/
PokerPlayerCombinationsController& PokerPlayerCombinations::GetController()
{
    return _controller;
}

const PokerPlayerCombinationsInfo& PokerPlayerCombinations::GetInfo() const
{
    return _info;
}

/*Cards ============================================================================================================================================================================*/
/*Info*/
const string PokerPlayerCardsInfo::ToString() const
{
    return _model.GetCards()[0].GetInfo().ToString() + " , " + _model.GetCards()[1].GetInfo().ToString();
}

const vector<Card>& PokerPlayerCardsInfo::GetCards() const
{
    return _model.GetCards();
}

/*Controller*/
void PokerPlayerCardsController::Reset()
{
    _model.ClearCards();
}

void PokerPlayerCardsController::SetCards(const vector<Card>& cards)
{
    for (const Card& card : cards)
    {
        _model.AddNewCard(card);
    }
}

/*Class*/
PokerPlayerCardsController& PokerPlayerCards::GetController()
{
    return _controller;
}

const PokerPlayerCardsInfo& PokerPlayerCards::GetInfo() const
{
    return _info;
}

/*Money ============================================================================================================================================================================*/
/*Model*/
const int PokerPlayerMoneyModel::GetBet() const
{
    return _bet;
}

const int PokerPlayerMoneyModel::GetMoney() const
{
    return _money;
}

void PokerPlayerMoneyModel::SetMoney(const int money)
{
    _money = money;
}

void PokerPlayerMoneyModel::SetBet(const int bet)
{
    _bet = bet;
}

/*Info*/
const int PokerPlayerMoneyInfo::GetBet() const
{
    return _model.GetBet();
}

const int PokerPlayerMoneyInfo::GetBalance() const
{
    return _model.GetMoney();
}

/*Controller*/
void PokerPlayerMoneyController::SetBet(const int bet)
{
    _model.SetBet(bet);
    _model.SetMoney(_model.GetMoney() - bet);
}

void PokerPlayerMoneyController::AddWinningMoney(const int winingMoney)
{
    _model.SetMoney(_model.GetMoney() + winingMoney);
}

/*Class*/
PokerPlayerMoneyController& PokerPlayerMoney::GetController()
{
    return _controller;
}

const PokerPlayerMoneyInfo& PokerPlayerMoney::GetInfo() const
{
    return _info;
}

/*Player ============================================================================================================================================================================*/
/*Model*/
const string PokerPlayerModel::GetName() const
{
    return _name;
}

const PokerPlayerType PokerPlayerModel::GetType() const
{
    return _type;
}

const PokerPlayerActionType PokerPlayerModel::GetAction() const
{
    return _currentAction;
}

void PokerPlayerModel::SetAction(const PokerPlayerActionType action)
{
    _currentAction = action;
}

/*Info*/
string PokerPlayerInfo::GetName() const
{
    return _model.GetName();
}

PokerPlayerType PokerPlayerInfo::GetType() const
{
    return _model.GetType();
}

PokerPlayerActionType PokerPlayerInfo::GetAction() const
{
    return _model.GetAction();
}

/*Controller*/
void PokerPlayerController::SetAction(const PokerPlayerActionType action)
{
    _model.SetAction(action);
}

/*Debugger*/
void PokerPlayersDebugger::ShowPlayerInfo(PokerPlayer& player)
{
    /*Name + turn*/
    cout << player.GetConfig().GetInfo().GetName() << " turn!" << endl;

    /*Start cards*/
    cout << "Start cards : " << player.GetCards().GetInfo().ToString() << endl;

    /*Combination*/
    cout << "Combination : ";
    const CardCombination& combination = player.GetCombinationsInfo().GetCombination();
    if (&combination) 
    {
        cout << combination.GetInfo().ToString();
    }
    else
    {
        cout << "nothing ";
    }
    cout << endl;

    /*Combination draw*/
    cout << "Combination draw : ";
    const CardCombinationDraw& combinationDraw = player.GetCombinationsInfo().GetCombinationDraw();
    if (&combinationDraw)
    {
        cout << combinationDraw.GetInfo().GetName() <<" collected!";
    }
    else
    {
        cout << "nothing ";
    }
    cout << endl;

    /*Money*/
    cout << "Money : " << player.GetMoney().GetInfo().GetBalance() << endl;

    /*Bet*/
    cout << "Bet : " << player.GetMoney().GetInfo().GetBet() << endl;

    /*Action*/
    string actions[] = { "Call", "Check", "Fold", "AllIn", "Raise", "Nothing" };
    cout << "Action : " << actions[(int)(player.GetConfig().GetInfo().GetAction())] << endl;

    /*End*/
    cout << endl;
}

/*Config*/
const PokerPlayerInfo& PokerPlayerConfig::GetInfo() const
{
    return _info;
}

PokerPlayerController& PokerPlayerConfig::GetController()
{
    return _controller;
}

/*Class*/
void PokerPlayer::DoAction(PokerPlayer* previousPlayer, const vector<Card>& cardsOnDeck, const PokerStage stage, const int bank){}
//void PokerPlayer::DoAction(shared_ptr<PokerPlayer> previousPlayer, const vector<Card>& cardsOnDeck, const PokerStage stage, const int bank) {}

void PokerPlayer::ResetBeforeNextStage()
{
    Combinations.GetController().ResetCombination();
    Combinations.GetController().ResetCombinationDraw();
    Money.GetController().SetBet(0);

    if (Config.GetInfo().GetAction() != PokerPlayerActionType::Fold)
    {
        Config.GetController().SetAction(PokerPlayerActionType::Nothing);
    }
}

void PokerPlayer::ResetBeforeNextRound()
{
    Combinations.GetController().ResetCombination();
    Combinations.GetController().ResetCombinationDraw();
    Money.GetController().SetBet(0);
    _cards.GetController().Reset();
    Config.GetController().SetAction(PokerPlayerActionType::Nothing);
}

PokerPlayerConfig& PokerPlayer::GetConfig()
{
    return Config;
}

const PokerPlayerCombinationsInfo& PokerPlayer::GetCombinationsInfo() const
{
    return Combinations.GetInfo();
}

PokerPlayerMoney& PokerPlayer::GetMoney()
{
    return Money;
}

PokerPlayerCards& PokerPlayer::GetCards()
{
    return _cards;
}

/*Game actions*/
void PokerPlayer::Fold() 
{
    ResetBeforeNextRound();
    Config.GetController().SetAction(PokerPlayerActionType::Fold);
}

void PokerPlayer::Call(PokerPlayer* previousPlayer)
{
    Money.GetController().SetBet(previousPlayer->GetMoney().GetInfo().GetBet());
    Config.GetController().SetAction(PokerPlayerActionType::Call);
}

void PokerPlayer::Check() 
{
    Money.GetController().SetBet(0);
    Config.GetController().SetAction(PokerPlayerActionType::Check);
}

void PokerPlayer::AllIn() 
{
    Money.GetController().SetBet(Money.GetInfo().GetBalance());
    Config.GetController().SetAction(PokerPlayerActionType::AllIn);
}

void PokerPlayer::DoBet() {}

void PokerPlayer::RaiseBet(const int currentBet) {}