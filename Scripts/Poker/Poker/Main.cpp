#include "PokerComponentsSource.h"
#include "DillerSource.h" 


void ResetPlayersBeforeNextStage(PokerPlayersStack& stack)
{
	shared_ptr<PokerPlayersStackElement> currentElement = stack.GetInfo().GetTop();

	while (currentElement != nullptr)
	{
		currentElement->player->ResetBeforeNextStage();
		currentElement = currentElement->next;
	}
}

void ChooseWinner(const PokerPlayersStack& stack)
{
	shared_ptr<PokerPlayersStackElement> currentElement = stack.GetInfo().GetTop();
	//shared_ptr<PokerPlayer> winner = currentElement->player;
	PokerPlayer* winner = currentElement->player;

	while (currentElement != nullptr)
	{
		int currentStrangth = currentElement->player->GetCombinationsInfo().GetCombination().GetInfo().GetStrength();
		int winnerStrangth = winner->GetCombinationsInfo().GetCombination().GetInfo().GetStrength();

		if (winnerStrangth < currentStrangth)
		{
			winner = currentElement->player;
		}

		currentElement = currentElement->next;
		getchar();
	}

	cout << "Winner is - " << winner->GetConfig().GetInfo().GetName() << endl;
}

void StartStage(PokerPlayersStack& stack, const vector<Card>& cardsOnDeck, const PokerStage currentStage, const int bank)
{
	bool isAllPlayersHasSameBet = true;
	//shared_ptr<PokerPlayer> lastSuitablePlayer = nullptr;
	PokerPlayer* lastSuitablePlayer = nullptr;
	shared_ptr<PokerPlayersStackElement> currentElement = stack.GetInfo().GetTop();
	int currentBet = 0, highestBet = 1;

	while (true)
	{
		while (currentElement != nullptr)
		{
			//shared_ptr<PokerPlayer> currentPlayer = currentElement->player;
			PokerPlayer* currentPlayer = currentElement->player;
			currentBet = currentPlayer->GetMoney().GetInfo().GetBet();

			if (currentBet < highestBet && currentPlayer->GetConfig().GetInfo().GetAction() != PokerPlayerActionType::Fold)
			{
				currentPlayer->DoAction(lastSuitablePlayer, cardsOnDeck, currentStage, bank);
				currentBet = currentPlayer->GetMoney().GetInfo().GetBet();

				if (currentBet > highestBet)
				{
					highestBet = currentBet;
					lastSuitablePlayer = currentPlayer;
					isAllPlayersHasSameBet = false;
				}
			}

			currentElement = currentElement->next;
		}

		if (isAllPlayersHasSameBet == true)
		{
			break;
		}
		else
		{
			currentElement = stack.GetInfo().GetTop();
			isAllPlayersHasSameBet = true;
			getchar();
		}
	}
}

int main()
{
	/*Players*/
	HumanPlayer humanPlayer(PokerPlayerType::Human, 10000, "Artem");
	PokerBot bots[] = { 
		PokerBot(PokerPlayerType::Bot, 10000, "Bot1", 10) ,
		//PokerBot(PokerPlayerType::Bot, 10000, "Bot2", 10),
		//PokerBot(PokerPlayerType::Bot, 10000, "Bot3", 10),
		//PokerBot(PokerPlayerType::Bot, 10000, "Bot4", 10)
	};

	/*Stack*/
	PokerPlayersStack stack{};

	/*Stack initializing*/
	stack.GetController().Push(&humanPlayer);
	for (int i = 0; i < 1; i++)
	{
		stack.GetController().Push(&bots[i]);
	}

	/*Diller*/
	Diller diller{};

	/*PokerStage*/
	PokerStage currentStage = PokerStage::PreFlop;

	/*PreFlop*/
	diller.GetDeck().GetController().ShuffleCards();
	diller.GetDeck().GetController().GiveCards(&stack);
	StartStage(stack, diller.GetCardsOnTable().GetInfo().GetCardsOnTable(), currentStage, diller.GetBank().GetInfo().GetMoney());
	diller.GetBank().GetController().GatherMoney(&stack);
	ResetPlayersBeforeNextStage(stack);

	/*Flop*/
	currentStage = PokerStage::Flop;
	diller.GetCardsOnTable().GetController().OpenCards(currentStage);
	StartStage(stack, diller.GetCardsOnTable().GetInfo().GetCardsOnTable(), currentStage, diller.GetBank().GetInfo().GetMoney());
	diller.GetBank().GetController().GatherMoney(&stack);
	ResetPlayersBeforeNextStage(stack);

	/*Tern*/
	currentStage = PokerStage::Tern;
	diller.GetCardsOnTable().GetController().OpenCards(currentStage);
	StartStage(stack, diller.GetCardsOnTable().GetInfo().GetCardsOnTable(), currentStage, diller.GetBank().GetInfo().GetMoney());
	diller.GetBank().GetController().GatherMoney(&stack);
	ResetPlayersBeforeNextStage(stack);

	/*River*/
	currentStage = PokerStage::River;
	diller.GetCardsOnTable().GetController().OpenCards(currentStage);
	StartStage(stack, diller.GetCardsOnTable().GetInfo().GetCardsOnTable(), currentStage, diller.GetBank().GetInfo().GetMoney());
	diller.GetBank().GetController().GatherMoney(&stack);

	/*Final*/
	currentStage = PokerStage::Final;
	ChooseWinner(stack);
	return 0;

	//FlushRoyalDraw combination(CardCombinationDrawType::StraightDrawE, "Set");
	//vector<Card> cardsOnDeck =
	//{
	//	Card(CardRank::Ace, CardSuit::Spade),
	//	Card(CardRank::King, CardSuit::Spade),
	//	Card(CardRank::Queen, CardSuit::Spade),
	//	Card(CardRank::Ten, CardSuit::Spade),
	//	//Card(CardRank::Valet, CardSuit::Spade),
	//};
	//vector<Card> playerCards =
	//{
	//	//Card(CardRank::Ten, CardSuit::Spade),
	//	//Card(CardRank::King, CardSuit::Spade)
	//};


	//bool result = combination.IsPresentedIn(cardsOnDeck, playerCards);
	//
	//if (result == true)
	//	cout << "true" << endl;

	//return 0;
}