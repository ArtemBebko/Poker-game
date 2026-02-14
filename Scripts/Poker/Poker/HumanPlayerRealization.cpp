#include "PokerPlayersSource.h"


/*Game actions*/
void HumanPlayer::DoBet()
{
    //Money.GetController().SetBet(10);
    //Config.GetController().SetAction(PokerPlayerActionType::Call);
}

void HumanPlayer::RaiseBet(const int currentBet)
{
    //Money.GetController().SetBet(currentBet + 10);
    //Config.GetController().SetAction(PokerPlayerActionType::Raise);
}

void ShowMenu()
{
    cout << "Possible Actions :" << endl;
    cout << "0 - Fold" << endl;
    cout << "1 - Call" << endl;
    cout << "2 - DoBet" << endl;
    cout << "3 - Raise" << endl;
    cout << "4 - AllIn" << endl;
    cout << "5 - Check" << endl;
}

void HumanPlayer::DoAction(PokerPlayer* previousPlayer, const vector<Card>& cardsOnDeck, const PokerStage stage, const int bank)
//void HumanPlayer::DoAction(shared_ptr<PokerPlayer> previousPlayer, const vector<Card>& cardsOnDeck, const PokerStage stage, const int bank)
{
    Combinations.GetController().InitializeCurrentCombination(cardsOnDeck);
    Combinations.GetController().InitializeCurrentCombinationDraw(cardsOnDeck);

    //ShowMenu();
    //int choice = 0;
    //cout << "Enter choice :";
    //cin >> choice;

    //switch (choice)
    //{
    //    case 0:
    //        Fold();
    //        break;
    //    case 1:
    //        Call(previousPlayer);
    //        break;
    //    case 2:
    //        DoBet();
    //        break;
    //    case 3:
    //        RaiseBet(previousPlayer->GetMoney().GetInfo().GetBet());
    //        break;
    //    case 4:
    //        AllIn();
    //        break;
    //    case 5:
    //        Check();
    //        break;
    //}
    PokerPlayersDebugger::ShowPlayerInfo(*this);
}