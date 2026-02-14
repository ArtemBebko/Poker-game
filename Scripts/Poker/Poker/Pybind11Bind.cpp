#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include "DillerSource.h" 


using namespace pybind11;


PYBIND11_MODULE(CPPPartModule, m)
{
    /*Cards ========================================================================================================================================================================*/
    /*Suits*/
    enum_<CardSuit>(m, "CardSuit")
        .value("Heart", CardSuit::Heart)
        .value("Diamond", CardSuit::Diamond)
        .value("Club", CardSuit::Club)
        .value("Spade", CardSuit::Spade)
        .export_values();

    /*Ranks*/
    enum_<CardRank>(m, "CardRank")
        .value("Two", CardRank::Two)
        .value("Three", CardRank::Three)
        .value("Four", CardRank::Four)
        .value("Five", CardRank::Five)
        .value("Six", CardRank::Six)
        .value("Seven", CardRank::Seven)
        .value("Eight", CardRank::Eight)
        .value("Nine", CardRank::Nine)
        .value("Ten", CardRank::Ten)
        .value("Valet", CardRank::Valet)
        .value("Queen", CardRank::Queen)
        .value("King", CardRank::King)
        .value("Ace", CardRank::Ace)
        .export_values();

    /*Model*/
    class_<CardModel>(m, "CardModel")
        .def(init<const CardRank, const CardSuit>())
        .def(init<>())
        .def("GetCardRank", &CardModel::GetCardRank)
        .def("GetCardSuit", &CardModel::GetCardSuit);

    /*Info*/
    class_<CardInfo>(m, "CardInfo")
        .def(init<const CardModel&>())
        .def(init<>())
        .def("ToString", &CardInfo::ToString)
        .def("GetRank", &CardInfo::GetRank)
        .def("GetSuit", &CardInfo::GetSuit);

    /*Class*/
    class_<Card>(m, "Card")
        .def(init<const CardRank, const CardSuit>())
        .def(init<>())
        .def("GetInfo", &Card::GetInfo, return_value_policy::reference_internal);
    

    /*Components ==================================================================================================================================================================*/
    /*Stage*/
    enum_<PokerStage>(m, "PokerStage")
        .value("PreFlop", PreFlop)
        .value("Flop", Flop)
        .value("Tern", Tern)
        .value("River", River)
        .value("Final", Final)
        .export_values();


    /*CombinationDraws =============================================================================================================================================================*/
    /*Type*/
    enum_<CardCombinationDrawType>(m, "CardCombinationDrawType")
        .value("StraightDrawE", StraightDrawE)
        .value("FlushDrawE", FlushDrawE)
        .value("StraightFlushDrawE", StraightFlushDrawE)
        .value("FlushRoyalDrawE", FlushRoyalDrawE)
        .export_values();

    /*Model*/
    class_<CardCombinationDrawModel>(m, "CardCombinationDrawModel")
        .def(init<const CardCombinationDrawType, const string>())
        .def("GetName", &CardCombinationDrawModel::GetName)
        .def("GetType", &CardCombinationDrawModel::GetType);

    /*Info*/
    class_<CardCombinationDrawInfo>(m, "CardCombinationDrawInfo")
        .def(init<const CardCombinationDrawModel&>())
        .def("GetName", &CardCombinationDrawInfo::GetName)
        .def("GetType", &CardCombinationDrawInfo::GetType);

    /*Class*/
    //class_<CardCombinationDraw>(m, "CardCombinationDraw")
    class_<CardCombinationDraw, shared_ptr<CardCombinationDraw>>(m, "CardCombinationDraw")
        .def(init<const CardCombinationDrawType, const string>())
        .def("IsPresentedIn", &CardCombinationDraw::IsPresentedIn)
        .def("GetInfo", &CardCombinationDraw::GetInfo, return_value_policy::reference_internal);


    /*Childrens*/
    //class_<StraightDraw, CardCombinationDraw>(m, "StraightDraw")
    class_<StraightDraw, shared_ptr<StraightDraw>, CardCombinationDraw>(m, "StraightDraw")
        .def(init<const CardCombinationDrawType, const string>())
        .def("IsPresentedIn", &StraightDraw::IsPresentedIn);

    //class_<FlushDraw, CardCombinationDraw>(m, "FlushDraw")
    class_<FlushDraw, shared_ptr<FlushDraw>,CardCombinationDraw>(m, "FlushDraw")
        .def(init<const CardCombinationDrawType, const string>())
        .def("IsPresentedIn", &FlushDraw::IsPresentedIn);

    //class_<StraightFlushDraw, CardCombinationDraw>(m, "StraightFlushDraw")
    class_<StraightFlushDraw, shared_ptr<StraightFlushDraw>,CardCombinationDraw>(m, "StraightFlushDraw")
        .def(init<const CardCombinationDrawType, const string>())
        .def("IsPresentedIn", &StraightFlushDraw::IsPresentedIn);

    //class_<FlushRoyalDraw, CardCombinationDraw>(m, "FlushRoyalDraw")
    class_<FlushRoyalDraw, shared_ptr<FlushRoyalDraw>,CardCombinationDraw>(m, "FlushRoyalDraw")
        .def(init<const CardCombinationDrawType, const string>())
        .def("IsPresentedIn", &FlushRoyalDraw::IsPresentedIn);


    /*Combinations =================================================================================================================================================================*/
    /*Type*/
    enum_<CardCombinationType>(m, "CardCombinationType")
        .value("HighCardE", HighCardE)
        .value("PairE", PairE)
        .value("TwoPairE", TwoPairE)
        .value("SetE", SetE)
        .value("StraightE", StraightE)
        .value("FlushE", FlushE)
        .value("FullHouseE", FullHouseE)
        .value("KareE", KareE)
        .value("StraightFlushE", StraightFlushE)
        .value("FlushRoyalE", FlushRoyalE)
        .export_values();
    
    /*Checker*/
    class_<CardCombinationsChecker>(m, "CardCombinationsChecker")
        .def_static("IsCombinationPossible", &CardCombinationsChecker::IsCombinationPossible);

    /*Model*/
    class_<CardCombinationModel>(m, "CardCombinationModel")
        .def(init<const CardCombinationType, const string>())
        .def("GetType", &CardCombinationModel::GetType)
        .def("GetName", &CardCombinationModel::GetName)
        .def("GetCards", &CardCombinationModel::GetCards)
        .def("AddNewCard", &CardCombinationModel::AddNewCard)
        .def("ClearCards", &CardCombinationModel::ClearCards);

    /*Info*/
    class_<CardCombinationInfo>(m, "CardCombinationInfo")
        .def(init<const CardCombinationModel&>())
        .def("GetType", &CardCombinationInfo::GetType)
        .def("GetName", &CardCombinationInfo::GetName)
        .def("GetStrength", &CardCombinationInfo::GetStrength);

    /*Controller*/
    class_<CardCombinationController>(m, "CardCombinationController")
        .def(init<CardCombinationModel&>())
        .def("ClearCollectedCards", &CardCombinationController::ClearCollectedCards);

    /*Class*/
    //class_<CardCombination>(m, "CardCombination")
    class_<CardCombination, shared_ptr<CardCombination>>(m, "CardCombination")
        .def(init<const CardCombinationType, const string>())
        .def("TryToBeCollectedIn", &CardCombination::TryToBeCollectedIn)
        .def("GetInfo", &CardCombination::GetInfo, return_value_policy::reference_internal);


    /*Childrens*/
    //class_<HighCard, ,CardCombination>(m, "HighCard")
    class_<HighCard, shared_ptr<HighCard>, CardCombination>(m, "HighCard")
        .def(init<const CardCombinationType, const string>())
        .def("TryToBeCollectedIn", &HighCard::TryToBeCollectedIn);

    //class_<Pair,  CardCombination>(m, "Pair")
    class_<Pair, shared_ptr<Pair>,CardCombination>(m, "Pair")
        .def(init<const CardCombinationType, const string>())
        .def("TryToBeCollectedIn", &Pair::TryToBeCollectedIn);

    //class_<TwoPair,CardCombination>(m, "TwoPair")
    class_<TwoPair, shared_ptr<TwoPair>,CardCombination>(m, "TwoPair")
        .def(init<const CardCombinationType, const string>())
        .def("TryToBeCollectedIn", &TwoPair::TryToBeCollectedIn);

    //class_<Set, CardCombination>(m, "Set")
    class_<Set, shared_ptr<Set>,CardCombination>(m, "Set")
        .def(init<const CardCombinationType, const string>())
        .def("TryToBeCollectedIn", &Set::TryToBeCollectedIn);

    //class_<Straight,  CardCombination>(m, "Straight")
    class_<Straight, shared_ptr<Straight>,CardCombination>(m, "Straight")
        .def(init<const CardCombinationType, const string>())
        .def("TryToBeCollectedIn", &Straight::TryToBeCollectedIn);

    //class_<Flush,CardCombination>(m, "Flush")
    class_<Flush, shared_ptr<Flush> ,CardCombination>(m, "Flush")
        .def(init<const CardCombinationType, const string>())
        .def("TryToBeCollectedIn", &Flush::TryToBeCollectedIn);

    //class_<FullHouse, CardCombination>(m, "FullHouse")
    class_<FullHouse, shared_ptr<FullHouse>, CardCombination>(m, "FullHouse")
        .def(init<const CardCombinationType, const string>())
        .def("TryToBeCollectedIn", &FullHouse::TryToBeCollectedIn);

    //class_<Kare, CardCombination>(m, "Kare")
    class_<Kare, shared_ptr<Kare>,CardCombination>(m, "Kare")
        .def(init<const CardCombinationType, const string>())
        .def("TryToBeCollectedIn", &Kare::TryToBeCollectedIn);

    //class_<StraightFlush, CardCombination>(m, "StraightFlush")
    class_<StraightFlush, shared_ptr<StraightFlush>,CardCombination>(m, "StraightFlush")
        .def(init<const CardCombinationType, const string>())
        .def("TryToBeCollectedIn", &StraightFlush::TryToBeCollectedIn);

    //class_<FlushRoyal, CardCombination>(m, "FlushRoyal")
    class_<FlushRoyal, shared_ptr<FlushRoyal>, CardCombination>(m, "FlushRoyal")
        .def(init<const CardCombinationType, const string>())
        .def("TryToBeCollectedIn", &FlushRoyal::TryToBeCollectedIn);


    /*Players ======================================================================================================================================================================*/
    /*ActionType*/
    enum_<PokerPlayerActionType>(m, "PokerPlayerActionType")
        .value("Call", PokerPlayerActionType::Call)
        .value("Check", PokerPlayerActionType::Check)
        .value("Fold", PokerPlayerActionType::Fold)
        .value("AllIn", PokerPlayerActionType::AllIn)
        .value("Raise", PokerPlayerActionType::Raise)
		.value("Nothing", PokerPlayerActionType::Nothing)
        .export_values();

    /*PlayerType*/
    enum_<PokerPlayerType>(m, "PokerPlayerType")
        .value("Bot", PokerPlayerType::Bot)
        .value("Human", PokerPlayerType::Human)
        .export_values();

    /*Combinations ===================================================================================*/
    /*Cards Model*/
    class_<PokerPlayerCardsModel>(m, "PokerPlayerCardsModel")
        .def(init<>())
        .def("GetCards", &PokerPlayerCardsModel::GetCards)
        .def("ClearCards", &PokerPlayerCardsModel::ClearCards)
        .def("AddNewCard", &PokerPlayerCardsModel::AddNewCard);

    /*Model*/
    class_<PokerPlayerCombinationsModel>(m, "PokerPlayerCombinationsModel")
        .def(init<>())
        .def("GetCombination", &PokerPlayerCombinationsModel::GetCombination, return_value_policy::reference_internal)
        .def("SetCombiantion", &PokerPlayerCombinationsModel::SetCombination)
        .def("GetCombinationDraw", &PokerPlayerCombinationsModel::GetCombinationDraw, return_value_policy::reference_internal)
        .def("SetCombinationDraw", &PokerPlayerCombinationsModel::SetCombinationDraw);

    /*Info*/
    class_<PokerPlayerCombinationsInfo>(m, "PokerPlayerCombinationsInfo")
        .def(init<const PokerPlayerCombinationsModel&>())
        .def("GetCombination", &PokerPlayerCombinationsInfo::GetCombination, return_value_policy::reference_internal)
        .def("GetCombinationDraw", &PokerPlayerCombinationsInfo::GetCombinationDraw, return_value_policy::reference_internal);

    /*Controller*/
    class_<PokerPlayerCombinationsController>(m, "PokerPlayerCombinationsController")
        .def(init<PokerPlayerCombinationsModel&, PokerPlayerCardsModel&>())
        .def("InitializeCurrentCombination", &PokerPlayerCombinationsController::InitializeCurrentCombination)
        .def("InitializeCurrentCombinationDraw", &PokerPlayerCombinationsController::InitializeCurrentCombinationDraw)
        .def("ResetCombination", &PokerPlayerCombinationsController::ResetCombination)
        .def("ResetCombinationDraw", &PokerPlayerCombinationsController::ResetCombinationDraw);

    /*Class*/
    class_<PokerPlayerCombinations>(m, "PokerPlayerCombinations")
        .def(init<PokerPlayerCardsModel&>())
        .def("GetController", &PokerPlayerCombinations::GetController, return_value_policy::reference_internal)
        .def("GetInfo", &PokerPlayerCombinations::GetInfo, return_value_policy::reference_internal);

    /*Cards ===================================================================================*/
    /*Info*/
    class_<PokerPlayerCardsInfo>(m, "PokerPlayerCardsInfo")
        .def(init<const PokerPlayerCardsModel&>())
        .def("ToString", &PokerPlayerCardsInfo::ToString)
        .def("GetCards", &PokerPlayerCardsInfo::GetCards);

    /*Controller*/
    class_<PokerPlayerCardsController>(m, "PokerPlayerCardsController")
        .def(init<PokerPlayerCardsModel&>())
        .def("SetCards", &PokerPlayerCardsController::SetCards)
        .def("Reset", &PokerPlayerCardsController::Reset);

    /*Class*/
    class_<PokerPlayerCards>(m, "PokerPlayerCards")
        .def(init<PokerPlayerCardsModel&>())
        .def("GetController", &PokerPlayerCards::GetController, return_value_policy::reference_internal)
        .def("GetInfo", &PokerPlayerCards::GetInfo, return_value_policy::reference_internal);

    /*Money ===================================================================================*/
    /*Model*/
    class_<PokerPlayerMoneyModel>(m, "PokerPlayerMoneyModel")
        .def(init<const int>())
        .def("GetMoney", &PokerPlayerMoneyModel::GetMoney)
        .def("SetMoney", &PokerPlayerMoneyModel::SetMoney)
        .def("GetBet", &PokerPlayerMoneyModel::GetBet)
        .def("SetBet", &PokerPlayerMoneyModel::SetBet);

    /*Info*/
    class_<PokerPlayerMoneyInfo>(m, "PokerPlayerMoneyInfo")
        .def(init<const PokerPlayerMoneyModel&>())
        .def("GetBet", &PokerPlayerMoneyInfo::GetBet)
        .def("GetBalance", &PokerPlayerMoneyInfo::GetBalance);

    /*Controller*/
    class_<PokerPlayerMoneyController>(m, "PokerPlayerMoneyController")
        .def(init<PokerPlayerMoneyModel&>())
        .def("SetBet", &PokerPlayerMoneyController::SetBet)
        .def("AddWinningMoney", &PokerPlayerMoneyController::AddWinningMoney);

    /*Class*/
    class_<PokerPlayerMoney>(m, "PokerPlayerMoney")
        .def(init<const int>())
        .def("GetController", &PokerPlayerMoney::GetController, return_value_policy::reference_internal)
        .def("GetInfo", &PokerPlayerMoney::GetInfo, return_value_policy::reference_internal);

    /*Player ===================================================================================*/
    /*Model*/
    class_<PokerPlayerModel>(m, "PokerPlayerModel")
        .def(init<const PokerPlayerType, const string&>())
        .def("GetType", &PokerPlayerModel::GetType)
        .def("GetAction", &PokerPlayerModel::GetAction)
        .def("GetName", &PokerPlayerModel::GetName)
        .def("SetAction", &PokerPlayerModel::SetAction);

    /*Info*/
    class_<PokerPlayerInfo>(m, "PokerPlayerInfo")
        .def(init<const PokerPlayerModel&>())
        .def("GetType", &PokerPlayerInfo::GetType)
        .def("GetAction", &PokerPlayerInfo::GetAction)
        .def("GetName", &PokerPlayerInfo::GetName);

    /*Controller*/
    class_<PokerPlayerController>(m, "PokerPlayerController")
        .def(init<PokerPlayerModel&>())
        .def("SetAction", &PokerPlayerController::SetAction);

    /*Config*/
    class_<PokerPlayerConfig>(m, "PokerPlayerConfig")
        .def(init<const PokerPlayerType, const string&>())
        .def("GetInfo", &PokerPlayerConfig::GetInfo, return_value_policy::reference_internal)
        .def("GetController", &PokerPlayerConfig::GetController, return_value_policy::reference_internal);

    /*Class*/
    class_<PokerPlayer>(m, "PokerPlayer")
    //class_<PokerPlayer, shared_ptr<PokerPlayer>>(m, "PokerPlayer")
        .def(init<const PokerPlayerType, const int, const string&>())
        .def("ResetBeforeNextStage", &PokerPlayer::ResetBeforeNextStage)
        .def("ResetBeforeNextRound", &PokerPlayer::ResetBeforeNextRound)
        .def("GetCombinationsInfo", &PokerPlayer::GetCombinationsInfo, return_value_policy::reference_internal)
        .def("GetMoney", &PokerPlayer::GetMoney, return_value_policy::reference_internal)
        .def("GetCards", &PokerPlayer::GetCards, return_value_policy::reference_internal)
        .def("GetConfig", &PokerPlayer::GetConfig, return_value_policy::reference_internal)
        .def("DoAction", &PokerPlayer::DoAction)
        .def("Fold", &PokerPlayer::Fold)
        .def("Call", &PokerPlayer::Call)
        .def("Check", &PokerPlayer::Check)
        .def("AllIn", &PokerPlayer::AllIn);

    /*Debugger*/
    class_<PokerPlayersDebugger>(m, "PokerPlayersDebugger")
        .def_static("ShowPlayerInfo", &PokerPlayersDebugger::ShowPlayerInfo);

    /*Childrens*/
    class_<PokerBot, PokerPlayer>(m, "PokerBot")
    //class_<PokerBot, shared_ptr<PokerBot>, PokerPlayer>(m, "PokerBot")
        .def(init<const PokerPlayerType, const int, const string& ,const int>())
        .def("DoAction", &PokerBot::DoAction);

    class_<HumanPlayer, PokerPlayer>(m, "HumanPlayer")
    //class_<HumanPlayer, shared_ptr<HumanPlayer>, PokerPlayer>(m, "HumanPlayer")
        .def(init<const PokerPlayerType, const int, const string&>())
        .def("DoAction", &HumanPlayer::DoAction);


    /*Diller =======================================================================================================================================================================*/
    /*CardsDeck ===================================================================================*/
    /*Model*/
    class_<CardsDeckModel>(m, "CardsDeckModel")
        .def(init<>())
        .def("GetCards", &CardsDeckModel::GetCards);

    /*Controller*/
    class_<CardsDeckController>(m, "CardsDeckController")
        .def(init<CardsDeckModel&>())
        .def("ShuffleCards", &CardsDeckController::ShuffleCards)
        .def("GiveCardsF", &CardsDeckController::GiveCards);

    /*Exceptions invoker*/
    class_<CardsDeckExceptionsInvoker>(m, "CardsDeckExceptionInvoker")
        .def_static("ThrowPlayerEmptyException", &CardsDeckExceptionsInvoker::ThrowPlayerEmptyException)
        .def_static("ThrowPlayersStackEmptyException", &CardsDeckExceptionsInvoker::ThrowPlayersStackEmptyException);

    /*Class*/
    class_<CardsDeck>(m, "CardsDeck")
        .def(init<CardsDeckModel&>())
        .def("GetController", &CardsDeck::GetController, return_value_policy::reference_internal);

    /*Bank ===================================================================================*/
    /*Model*/
    class_<BankModel>(m, "BankModel")
        .def(init<>())
        .def("GetMoney", &BankModel::GetMoney)
        .def("SetMoney", &BankModel::SetMoney);

    /*Info*/
    class_<BankInfo>(m, "BankInfo")
        .def(init<const BankModel&>())
        .def("GetMoney", &BankInfo::GetMoney);

    /*Controller*/
    class_<BankController>(m, "BankController")
        .def(init<BankModel&>())
        .def("GatherMoney", &BankController::GatherMoney);

    /*Debugger*/
    class_<BankDebugger>(m, "BankDebugger")
        .def_static("ShowBank", &BankDebugger::ShowBank)
        .def_static("ShowAddedBetFrom", &BankDebugger::ShowAddedBetFrom);

    /*Exceptions invoker*/
    class_<BankExceptionsInvoker>(m, "BankExceptionInvoker")
        .def_static("ThrowPlayersStackEmptyException", &BankExceptionsInvoker::ThrowPlayersStackEmptyException);

    /*Class*/
    class_<Bank>(m, "Bank")
        .def(init<>())
        .def("GetInfo", &Bank::GetInfo, return_value_policy::reference_internal)
        .def("GetController", &Bank::GetController, return_value_policy::reference_internal);

    /*CardsOnTable ===================================================================================*/
    /*Model*/
    class_<CardsOnTableModel>(m, "CardsOnTableModel")
        .def(init<>())
        .def("GetCards", &CardsOnTableModel::GetCards)
        .def("AddNewCard", &CardsOnTableModel::AddNewCard);

    /*Info*/
    class_<CardsOnTableInfo>(m, "CardsOnTableInfo")
        .def(init<const CardsOnTableModel&>())
        .def("GetCardsOnTable", &CardsOnTableInfo::GetCardsOnTable, return_value_policy::reference_internal)
        .def("GetLastCardOnTable", &CardsOnTableInfo::GetLastCardOnTable, return_value_policy::reference_internal);

    /*Debugger*/
    class_<CardsOnTableDebugger>(m, "CardsOnTableDebugger")
        .def_static("ShowCardsOnTable", &CardsOnTableDebugger::ShowCardsOnTable);

    /*Controller*/
    class_<CardsOnTableController>(m, "CardsOnTableController")
        .def(init<CardsOnTableModel&, CardsDeckModel&>())
        .def("OpenCards", &CardsOnTableController::OpenCards);

    /*Class*/
    class_<CardsOnTable>(m, "CardsOnTable")
        .def(init<CardsDeckModel&>())
        .def("GetController", &CardsOnTable::GetController, return_value_policy::reference_internal)
        .def("GetInfo", &CardsOnTable::GetInfo, return_value_policy::reference_internal);

    /*Diller ===================================================================================*/
    /*Class*/
    class_<Diller>(m, "Diller")
        .def(init<>())
        .def("GetDeck", &Diller::GetDeck, return_value_policy::reference_internal)
        .def("GetBank", &Diller::GetBank, return_value_policy::reference_internal)
        .def("GetCardsOnTable", &Diller::GetCardsOnTable, return_value_policy::reference_internal);


    /*Players stack ================================================================================================================================================================*/
    /*Stack element*/
    //class_<PokerPlayersStackElement>(m, "PokerPlayersStackElement")
    class_<PokerPlayersStackElement, shared_ptr<PokerPlayersStackElement>>(m, "PokerPlayersStackElement")
        .def(init<>())
        .def_readwrite("player", &PokerPlayersStackElement::player, return_value_policy::reference_internal)
        .def_readwrite("next", &PokerPlayersStackElement::next, return_value_policy::reference_internal);

    /*Model*/
    class_<PokerPlayersStackModel>(m, "PokerPlayersStackModel")
        .def(init<>())
        .def_readwrite("TopElement", &PokerPlayersStackModel::TopElement, return_value_policy::reference_internal);

    /*Info*/
    class_<PokerPlayersStackInfo>(m, "PokerPlayersStackInfo")
        .def(init<const PokerPlayersStackModel&>())
        .def("IsEmpty", &PokerPlayersStackInfo::IsEmpty)
        .def("GetTop", &PokerPlayersStackInfo::GetTop, return_value_policy::reference_internal);

    /*Debugger*/
    class_<PokerPlayersStackDebugger>(m, "PokerPlayersStackDebugger")
        .def_static("ShowElementAddingToStack", &PokerPlayersStackDebugger::ShowElementAddingToStack)
        .def_static("ShowStackCleared", &PokerPlayersStackDebugger::ShowStackCleared);

    /*Exceptions invoker*/
    class_<PokerPlayersStackExceptionsInvoker>(m, "PokerPlayersStackExceptionsInvoker")
        .def_static("ThrowPlayersStackEmptyException", &PokerPlayersStackExceptionsInvoker::ThrowPlayersStackEmptyException)
        .def_static("ThrowPlayerEmptyException", &PokerPlayersStackExceptionsInvoker::ThrowPlayerEmptyException);

    /*Controller*/
    class_<PokerPlayersStackController>(m, "PokerPlayersStackController")
        .def(init<PokerPlayersStackModel&>())
        .def("Push", &PokerPlayersStackController::Push);
        //.def("Clear", &PokerPlayersStackController::Clear);

    /*Class*/
    class_<PokerPlayersStack>(m, "PokerPlayersStack")
        .def(init<>())
        .def("GetInfo", &PokerPlayersStack::GetInfo, return_value_policy::reference_internal)
        .def("GetController", &PokerPlayersStack::GetController, return_value_policy::reference_internal);
}

//python CPPPartBindingSetup.py build_ext --inplace