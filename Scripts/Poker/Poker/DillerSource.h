#pragma once


#include "PokerPlayersStackSource.h"


/*CardsDeck =======================================================================================================================================================================*/
/*Model*/
class CardsDeckModel
{
	private:
		vector<Card> _cards;

	public:
		CardsDeckModel() : _cards{
		Card(CardRank::Two, CardSuit::Heart), Card(CardRank::Three, CardSuit::Heart),
		Card(CardRank::Four, CardSuit::Heart), Card(CardRank::Five, CardSuit::Heart),
		Card(CardRank::Six, CardSuit::Heart), Card(CardRank::Seven, CardSuit::Heart),
		Card(CardRank::Eight, CardSuit::Heart), Card(CardRank::Nine, CardSuit::Heart),
		Card(CardRank::Ten, CardSuit::Heart), Card(CardRank::Valet, CardSuit::Heart),
		Card(CardRank::Queen, CardSuit::Heart), Card(CardRank::King, CardSuit::Heart),
		Card(CardRank::Ace, CardSuit::Heart),

		Card(CardRank::Two, CardSuit::Diamond), Card(CardRank::Three, CardSuit::Diamond),
		Card(CardRank::Four, CardSuit::Diamond), Card(CardRank::Five, CardSuit::Diamond),
		Card(CardRank::Six, CardSuit::Diamond), Card(CardRank::Seven, CardSuit::Diamond),
		Card(CardRank::Eight, CardSuit::Diamond), Card(CardRank::Nine, CardSuit::Diamond),
		Card(CardRank::Ten, CardSuit::Diamond), Card(CardRank::Valet, CardSuit::Diamond),
		Card(CardRank::Queen, CardSuit::Diamond), Card(CardRank::King, CardSuit::Diamond),
		Card(CardRank::Ace, CardSuit::Diamond),

		Card(CardRank::Two, CardSuit::Club), Card(CardRank::Three, CardSuit::Club),
		Card(CardRank::Four, CardSuit::Club), Card(CardRank::Five, CardSuit::Club),
		Card(CardRank::Six, CardSuit::Club), Card(CardRank::Seven, CardSuit::Club),
		Card(CardRank::Eight, CardSuit::Club), Card(CardRank::Nine, CardSuit::Club),
		Card(CardRank::Ten, CardSuit::Club), Card(CardRank::Valet, CardSuit::Club),
		Card(CardRank::Queen, CardSuit::Club), Card(CardRank::King, CardSuit::Club),
		Card(CardRank::Ace, CardSuit::Club),

		Card(CardRank::Two, CardSuit::Spade), Card(CardRank::Three, CardSuit::Spade),
		Card(CardRank::Four, CardSuit::Spade), Card(CardRank::Five, CardSuit::Spade),
		Card(CardRank::Six, CardSuit::Spade), Card(CardRank::Seven, CardSuit::Spade),
		Card(CardRank::Eight, CardSuit::Spade), Card(CardRank::Nine, CardSuit::Spade),
		Card(CardRank::Ten, CardSuit::Spade), Card(CardRank::Valet, CardSuit::Spade),
		Card(CardRank::Queen, CardSuit::Spade), Card(CardRank::King, CardSuit::Spade),
		Card(CardRank::Ace, CardSuit::Spade)
	} {}
		vector<Card>& GetCards();
};

/*Controller*/
class CardsDeckController
{
	private:
		CardsDeckModel& _model;

	public:
		CardsDeckController(CardsDeckModel& model) : _model(model) {}
		void ShuffleCards();
		void GiveCards(PokerPlayersStack* stack);
};

/*Exceptions invoker*/
class CardsDeckExceptionsInvoker
{
	public:
		static void ThrowPlayersStackEmptyException();
		static void ThrowPlayerEmptyException();
};

/*Class*/
class CardsDeck
{
	private:
		CardsDeckModel& _model;
		CardsDeckController _controller;

	public:
		CardsDeck(CardsDeckModel& model) : _model(model), _controller(_model) {}
		CardsDeckController& GetController();
};

/*Bank ============================================================================================================================================================================*/
/*Model*/
class BankModel
{
	private:
		int _money = 0;

	public:
		BankModel() {}
		void SetMoney(const int money);
		const int GetMoney() const;
};

/*Info*/
class BankInfo
{
	private:
		const BankModel& _model;

	public:
		BankInfo(const BankModel& model) : _model(model) {}
		const int GetMoney() const;
};

/*Controller*/
class BankController
{
	private:
		BankModel& _model;

	public:
		BankController(BankModel& model) : _model(model) {}
		void GatherMoney(const PokerPlayersStack* stack);
};

/*Exceptions invoker*/
class BankExceptionsInvoker
{
	public:
		static void ThrowPlayersStackEmptyException();
};

/*Debugger*/
class BankDebugger
{
	public:
		static void ShowBank(const int bank);
		static void ShowAddedBetFrom(PokerPlayer& player);
};

/*Class*/
class Bank
{
	private:
		BankModel _model;
		BankController _controller;
		BankInfo _info;

	public:
		Bank() : _model(), _controller(_model), _info(_model) {}
		const BankInfo& GetInfo() const;
		BankController& GetController();
};

/*CardsOnTable ====================================================================================================================================================================*/
/*Model*/
class CardsOnTableModel
{
	private:
		vector<Card> _cardsOnTable;

	public:
		CardsOnTableModel() : _cardsOnTable() {}
		const vector<Card>& GetCards() const;
		void AddNewCard(const Card& card);
};

/*Info*/
class CardsOnTableInfo
{
	private:
		const CardsOnTableModel& _model;

	public:
		CardsOnTableInfo(const CardsOnTableModel& model) : _model(model) {}
		const vector<Card>& GetCardsOnTable() const;
		const Card& GetLastCardOnTable() const;
};

/*Debugger*/
class CardsOnTableDebugger
{
	public:
		static void ShowCardsOnTable(const vector<Card>& cardsOnTable);
};

/*Controller*/
class CardsOnTableController
{
	private:
		CardsOnTableModel& _model;
		CardsDeckModel& _cardsDeckModel;

	public:
		CardsOnTableController(CardsOnTableModel& model, CardsDeckModel& cardsDeckModel) : _model(model), _cardsDeckModel(cardsDeckModel) {}
		void OpenCards(const PokerStage stage);
};

/*Class*/
class CardsOnTable
{
	private:
		CardsOnTableModel _model;
		CardsOnTableController _controller;
		CardsOnTableInfo _info;

	public:
		CardsOnTable(CardsDeckModel& cardsDeckModel) : _model(), _controller(_model, cardsDeckModel), _info(_model) {}
		CardsOnTableController& GetController();
		const CardsOnTableInfo& GetInfo() const;
};

/*Diller ==========================================================================================================================================================================*/
/*Class*/
class Diller 
{
	private:
		CardsDeckModel _cardsDeckModel;
		CardsDeck _deck;
		Bank _bank;
		CardsOnTable _cardsOTable;

	public:
		Diller() : _cardsDeckModel(), _deck(_cardsDeckModel), _bank(), _cardsOTable(_cardsDeckModel) {}
		CardsDeck& GetDeck();
		Bank& GetBank();
		CardsOnTable& GetCardsOnTable();
};