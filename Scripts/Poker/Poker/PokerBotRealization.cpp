#include "PokerPlayersSource.h"


/*Additional functions =============================================================================================================================================================*/
double PokerBot::CalculateHandWinProbability()
{
    /*                       HighCard, Pair, TwoPair, Set, Straight, Flush, FullHouse, Kare, StraightFlush, FlushRoyal*/
    double probabilityArrary[] = { 0.20, 0.3, 0.4, 0.55, 0.65, 0.75, 0.85, 0.90, 0.95, 1 };
    return probabilityArrary[(int)(Combinations.GetInfo().GetCombination().GetInfo().GetType())];
}

/*Game actions*/
void PokerBot::DoBet()
{
    Money.GetController().SetBet(_defaultBet);
    Config.GetController().SetAction(PokerPlayerActionType::Call);
}

void PokerBot::RaiseBet(const int currentBet)
{
    Money.GetController().SetBet(currentBet + 2 * _defaultBet);
    Config.GetController().SetAction(PokerPlayerActionType::Raise);
}

void PokerBot::DoAction(PokerPlayer* previousPlayer, const vector<Card>& cardsOnDeck, const PokerStage stage, const int bank)
//void PokerBot::DoAction(shared_ptr<PokerPlayer> previousPlayer, const vector<Card>& cardsOnDeck, const PokerStage stage, const int bank)
{
    if (previousPlayer && previousPlayer->GetMoney().GetInfo().GetBet() > Money.GetInfo().GetBalance())
    {
        Fold();
        return;
    }

    Combinations.GetController().InitializeCurrentCombination(cardsOnDeck);
    Combinations.GetController().InitializeCurrentCombinationDraw(cardsOnDeck);

    switch (stage)
    {
        case PokerStage::PreFlop:
            previousPlayer ? Call(previousPlayer) : DoBet();
            break;

        default :
            if (previousPlayer)
            {
                int call = previousPlayer->GetMoney().GetInfo().GetBet() - Money.GetInfo().GetBet();
                double potOdds = (double)call / (double)(bank + call); 
                double winProbability = CalculateHandWinProbability();

                switch (previousPlayer->GetConfig().GetInfo().GetAction())
                {
                    case PokerPlayerActionType::Check:
                        if (winProbability >= potOdds)
                        {
                            bool isCanDoRaiseOn = (Combinations.GetInfo().GetCombination().GetInfo().GetType() >= CardCombinationType::SetE || &(Combinations.GetInfo().GetCombinationDraw()));
                            isCanDoRaiseOn ? RaiseBet(previousPlayer->GetMoney().GetInfo().GetBet()) : DoBet();
                        }
                        else
                        {
                            Check();
                        }
                        break;

                    case PokerPlayerActionType::Call:
                        if (winProbability >= potOdds)
                        {
                            bool isCanDoRaiseOn = (Combinations.GetInfo().GetCombination().GetInfo().GetType() >= CardCombinationType::SetE || &(Combinations.GetInfo().GetCombinationDraw()));
                            isCanDoRaiseOn ? RaiseBet(previousPlayer->GetMoney().GetInfo().GetBet()) : Call(previousPlayer);
                        }
                        else
                        {
                            double difference = -1 * (winProbability - potOdds);
                            (difference > 1.5 * CalculateHandWinProbability() && &(Combinations.GetInfo().GetCombinationDraw()) ? Fold() : Call(previousPlayer));
                        }
                        break;

                    case PokerPlayerActionType::Raise:
                        if (winProbability >= potOdds)
                        {
                            Call(previousPlayer);
                        }
                        else
                        {
                            double difference = -1 * (winProbability - potOdds);
                            (difference > 1.5 * CalculateHandWinProbability() && &(Combinations.GetInfo().GetCombinationDraw()) ? Fold() : Call(previousPlayer));
                        }
                        break;

                    case PokerPlayerActionType::AllIn:
                        bool isCanCall = Combinations.GetInfo().GetCombination().GetInfo().GetType() >= CardCombinationType::FlushE;
                        isCanCall ? Call(previousPlayer) : Fold();
                        break;
                }
            }
            else
            {
                if (stage != PokerStage::Tern && stage != PokerStage::River)
                {
                    DoBet();
                }
                else
                {
                    bool isCanDoBet = Money.GetInfo().GetBalance() > _defaultBet && CalculateHandWinProbability() > 0.4;
                    isCanDoBet ? DoBet() : Check();
                }
            }
            break;
    }
    PokerPlayersDebugger::ShowPlayerInfo(*this);
}