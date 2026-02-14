#pragma once


#include "PokerPlayersSource.h"


/*Element*/
struct PokerPlayersStackElement
{
	PokerPlayer* player = nullptr; 
	//PokerPlayersStackElement* next = nullptr;
	//shared_ptr<PokerPlayer> player = nullptr;
	shared_ptr<PokerPlayersStackElement> next = nullptr;
};

/*Model*/
class PokerPlayersStackModel
{
	public:
		//PokerPlayersStackElement* TopElement;
		shared_ptr<PokerPlayersStackElement> TopElement;

	public:
		PokerPlayersStackModel() : TopElement(nullptr) {}
};

/*Info*/
class PokerPlayersStackInfo
{
	private:
		const PokerPlayersStackModel& _model;

	public:
		PokerPlayersStackInfo(const PokerPlayersStackModel& model) : _model(model) {}
		bool IsEmpty() const;
		//PokerPlayersStackElement* GetTop() const;
		shared_ptr<PokerPlayersStackElement> GetTop() const;
};

/*Debugger*/
class PokerPlayersStackDebugger
{
	public:
		static void ShowElementAddingToStack(PokerPlayersStackElement& element);
		static void ShowStackCleared();
};

/*Exceptions invoker*/
class PokerPlayersStackExceptionsInvoker
{
	public:
		static void ThrowPlayersStackEmptyException();
		static void ThrowPlayerEmptyException();
};

/*Controller*/
class PokerPlayersStackController
{
	private:
		PokerPlayersStackModel& _model;

	public:
		PokerPlayersStackController(PokerPlayersStackModel& model) : _model(model) {}
		void Push(PokerPlayer* newPlayer);
		//void Clear();
};

/*Class*/
class PokerPlayersStack 
{
	private:
		PokerPlayersStackModel _model;
		PokerPlayersStackInfo _info;
		PokerPlayersStackController _controller;

	public:
		PokerPlayersStack() : _model(), _controller(_model), _info(_model) {}
		const PokerPlayersStackInfo& GetInfo() const;
		PokerPlayersStackController& GetController();
};