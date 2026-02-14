#pragma once


#include "CardCombinationsSource.h"
#include "CardCombinationDrawsSource.h"
#include "PokerComponentsSource.h"
#include <memory>


/*ActionType*/
enum PokerPlayerActionType
{
	Call = 0,
	Check = 1,
	Fold = 2,
	AllIn = 3,
	Raise = 4,
	Nothing = 5
};

/*PlayerType*/
enum PokerPlayerType
{
	Bot = 1,
	Human = 2,
};

/*Combinations ====================================================================================================================================================================*/
/*Cards model*/
class PokerPlayerCardsModel
{
	private:
		vector<Card> _startCards;

	public:
		PokerPlayerCardsModel() {}
		const vector<Card>& GetCards() const;
		void AddNewCard(const Card& card);
		void ClearCards();
};

/*Model*/
class PokerPlayerCombinationsModel
{
	private:
		shared_ptr<CardCombination> _currentCombination = nullptr;
		shared_ptr<CardCombinationDraw> _currentCombinationDraw = nullptr;
		//CardCombination* CurrentCombination = nullptr;
		//CardCombinationDraw* CurrentCombinationDraw = nullptr;

	public:
		PokerPlayerCombinationsModel() {}
		const shared_ptr<CardCombination>& GetCombination() const;
		const shared_ptr<CardCombinationDraw>& GetCombinationDraw() const;
		void SetCombination(const shared_ptr<CardCombination>& combination);
		void SetCombinationDraw(const shared_ptr<CardCombinationDraw>& combinationDraw);
};

/*Info*/
class PokerPlayerCombinationsInfo
{
	private:
		const PokerPlayerCombinationsModel& _model;

	public:
		PokerPlayerCombinationsInfo(const PokerPlayerCombinationsModel& model) : _model(model) {}
		const CardCombination& GetCombination() const;
		const CardCombinationDraw& GetCombinationDraw() const;
};

/*Controller*/
class PokerPlayerCombinationsController
{
	private:
		PokerPlayerCombinationsModel& _model;
		PokerPlayerCardsModel& _playerCardsModel;

	public:
		PokerPlayerCombinationsController(PokerPlayerCombinationsModel& model, PokerPlayerCardsModel& playerCardsModel) : _model(model), _playerCardsModel(playerCardsModel) {}
		void InitializeCurrentCombination(const vector<Card>& cardsOnDeck);
		void InitializeCurrentCombinationDraw(const vector<Card>& cardsOnDeck);
		void ResetCombination();
		void ResetCombinationDraw();
};

/*Class*/
class PokerPlayerCombinations
{
	private:
		PokerPlayerCombinationsModel _model;
		PokerPlayerCombinationsInfo _info;
		PokerPlayerCombinationsController _controller;

	public:
		PokerPlayerCombinations(PokerPlayerCardsModel& playerCardsModel) : _model(), _controller(_model, playerCardsModel), _info(_model) {}
		PokerPlayerCombinationsController& GetController();
		const PokerPlayerCombinationsInfo& GetInfo() const;
};

/*Cards ===========================================================================================================================================================================*/
/*Info*/
class PokerPlayerCardsInfo
{
	private:
		const PokerPlayerCardsModel& _model;

	public:
		PokerPlayerCardsInfo(const PokerPlayerCardsModel& model) : _model(model) {}
		const string ToString() const;
		const vector<Card>& GetCards() const;
};

/*Controller*/
class PokerPlayerCardsController
{
	private:
		PokerPlayerCardsModel& _model;

	public:
		PokerPlayerCardsController(PokerPlayerCardsModel& model) : _model(model) {}
		void SetCards(const vector<Card>& cards);
		void Reset();
};

/*Class*/
class PokerPlayerCards
{
	private:
		PokerPlayerCardsModel& _model;
		PokerPlayerCardsController _controller;
		PokerPlayerCardsInfo _info;

	public:
		PokerPlayerCards(PokerPlayerCardsModel& model) : _model(model), _controller(_model), _info(_model) {}
		PokerPlayerCardsController& GetController();
		const PokerPlayerCardsInfo& GetInfo() const;
};

/*Money ===========================================================================================================================================================================*/
/*Model*/
class PokerPlayerMoneyModel
{
	private:
		int _money = 0;
		int _bet = 0;

	public:
		PokerPlayerMoneyModel(const int money) : _money(money) {}
		const int GetMoney() const;
		const int GetBet() const;
		void SetMoney(const int money);
		void SetBet(const int bet);
};

/*Info*/
class PokerPlayerMoneyInfo
{
	private:
		const PokerPlayerMoneyModel& _model;

	public:
		PokerPlayerMoneyInfo(const PokerPlayerMoneyModel& model) : _model(model){}
		const int GetBet() const;
		const int GetBalance() const;
};

/*Controller*/
class PokerPlayerMoneyController
{
	private:
		PokerPlayerMoneyModel& _model;

	public:
		PokerPlayerMoneyController(PokerPlayerMoneyModel& model) : _model(model) {}
		void SetBet(const int bet);
		void AddWinningMoney(const int winningMoney);
};

/*Class*/
class PokerPlayerMoney
{
	private :
		PokerPlayerMoneyModel _model;
		PokerPlayerMoneyController _controller;
		PokerPlayerMoneyInfo _info;

	public:
		PokerPlayerMoney(const int money) : _model(money), _controller(_model), _info(_model) {}
		PokerPlayerMoneyController& GetController();
		const PokerPlayerMoneyInfo& GetInfo() const;
};

/*Player ===========================================================================================================================================================================*/
/*Model*/
class PokerPlayerModel
{
	private:
		PokerPlayerType _type;
		PokerPlayerActionType _currentAction = PokerPlayerActionType::Nothing;
		string _name;

	public:
		PokerPlayerModel(const PokerPlayerType type, const string& name) : _type(type) , _name(name) {}
		const string GetName() const;
		const PokerPlayerType GetType() const;
		const PokerPlayerActionType GetAction() const;
		void SetAction(const PokerPlayerActionType action);
};

/*Info*/
class PokerPlayerInfo
{
	private:
		const PokerPlayerModel& _model;

	public:
		PokerPlayerInfo(const PokerPlayerModel& model) : _model(model) {}
		PokerPlayerType GetType() const;
		PokerPlayerActionType GetAction() const;
		string GetName() const;
};

/*Controller*/
class PokerPlayerController
{
	private:
		PokerPlayerModel& _model;

	public:
		PokerPlayerController(PokerPlayerModel& model) : _model(model) {}
		void SetAction(const PokerPlayerActionType action);
};

/*Config*/
class PokerPlayerConfig
{
	private:
		PokerPlayerModel _model;
		PokerPlayerInfo _info;
		PokerPlayerController _controller;

	public :
		PokerPlayerConfig(const PokerPlayerType type, const string& name ) : _model(type, name), _info(_model), _controller(_model) {}
		const PokerPlayerInfo& GetInfo() const;
		PokerPlayerController& GetController();
};

/*Class*/
class PokerPlayer 
{
	private:
		PokerPlayerCardsModel _cardsModel;
		PokerPlayerCards _cards;
	protected:
		PokerPlayerCombinations Combinations;
		PokerPlayerMoney Money;
		PokerPlayerConfig Config;

	public :
		PokerPlayer(const PokerPlayerType type, const int money, const string& name ) : Config(type, name), _cardsModel(), Money(money), _cards(_cardsModel), Combinations(_cardsModel) 
		{
			cout << name << " created!" << endl;
		}
		~PokerPlayer()
		{
			cout << Config.GetInfo().GetName() << " deleted!" << endl;
		}

		void ResetBeforeNextStage();
		void ResetBeforeNextRound();
		const PokerPlayerCombinationsInfo& GetCombinationsInfo() const;
		PokerPlayerConfig& GetConfig();
		PokerPlayerMoney& GetMoney();
		PokerPlayerCards& GetCards();
		virtual void DoAction(PokerPlayer* previousPlayer, const vector<Card>& cardsOnDeck , const PokerStage stage, const int bank);
		//virtual void DoAction(shared_ptr<PokerPlayer> previousPlayer, const vector<Card>& cardsOnDeck, const PokerStage stage, const int bank);
	
		/*For python human player*/
		void Fold();
		void Call(PokerPlayer* previousPlayer);
		void Check();
		void AllIn();

	protected:
		virtual void RaiseBet(const int currentBet);
		virtual void DoBet();
};

/*Debugger*/
class PokerPlayersDebugger
{
	public:
		static void ShowPlayerInfo(PokerPlayer& player);
};

/*Childrens*/
class PokerBot : public PokerPlayer 
{
	private:
		const int _defaultBet;

	public:
		PokerBot(const PokerPlayerType type,const int money, const string& name , const int defaultBet) : PokerPlayer(type, money, name), _defaultBet(defaultBet) {}
		void DoAction(PokerPlayer* previousPlayer, const vector<Card>& cardsOnDeck, const PokerStage stage, const int bank) override ;
		//void DoAction(shared_ptr<PokerPlayer> previousPlayer, const vector<Card>& cardsOnDeck, const PokerStage stage, const int bank) override ;
	protected:	
		void RaiseBet(const int currentBet) override;
		void DoBet() override;
	private:
		double CalculateHandWinProbability();
};

class HumanPlayer : public PokerPlayer 
{
	public:
		HumanPlayer(const PokerPlayerType type, const int money, const string& name) : PokerPlayer(type, money, name) {}
		void DoAction(PokerPlayer* previousPlayer, const vector<Card>& cardsOnDeck, const PokerStage stage, const int bank) override;
		//void DoAction(shared_ptr<PokerPlayer> previousPlayer, const vector<Card>& cardsOnDeck, const PokerStage stage, const int bank) override;
	protected:
		void RaiseBet(const int currentBet) override;
		void DoBet() override;
};