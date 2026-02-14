#include "PokerPlayersStackSource.h"


/*Controller*/
//void PokerPlayersStackController::Push(PokerPlayer* newPlayer)
//{
//	if (newPlayer != nullptr)
//	{
//		PokerPlayersStackElement* newElement = new PokerPlayersStackElement;
//		newElement->player = newPlayer; 
//		newElement->next = _model.TopElement;
//		_model.TopElement = newElement;
//
//      PokerPlayersStackDebugger::ShowElementAddingToStack(*newElement);
//	}
//	else
//	{
//      PokerPlayersStackExceptionsInvoker::ThrowPlayerEmptyException();
//	}
//}

void PokerPlayersStackController::Push(PokerPlayer* newPlayer)
{
    if (newPlayer != nullptr)
    {
        shared_ptr<PokerPlayersStackElement> newElement = make_shared<PokerPlayersStackElement>();
        //newElement->player = shared_ptr<PokerPlayer>(newPlayer); 
        newElement->player = newPlayer;
        newElement->next = _model.TopElement;
        _model.TopElement = newElement;

        PokerPlayersStackDebugger::ShowElementAddingToStack(*newElement);
    }
    else
    {
        PokerPlayersStackExceptionsInvoker::ThrowPlayerEmptyException();
    }
}

//void PokerPlayersStackController::Clear()
//{
//    while (_model.TopElement != nullptr)
//    {
//        PokerPlayersStackElement* currentElement = _model.TopElement;
//
//        _model.TopElement = currentElement->next;
//        
//        if (currentElement->player != nullptr)
//        {
//            delete currentElement->player;
//            currentElement->player = nullptr;
//        }
//
//        delete currentElement; 
//    }
//
//    PokerPlayersStackDebugger::ShowStackCleared();
//}

/*Debugger*/
void PokerPlayersStackDebugger::ShowElementAddingToStack(PokerPlayersStackElement& element)
{
    cout << element.player->GetConfig().GetInfo().GetName() << " added to stack" << endl;
}

void PokerPlayersStackDebugger::ShowStackCleared()
{
    cout << "Stack cleared !" << endl << endl;
}

/*Exceptions invoker*/
void PokerPlayersStackExceptionsInvoker::ThrowPlayersStackEmptyException()
{
    cout << "Stack is empty!" << endl << endl;
}

void PokerPlayersStackExceptionsInvoker::ThrowPlayerEmptyException()
{
    cout << "Cannot push in player's stack beacuse he is empty!" << endl;
}

/*Info*/
//PokerPlayersStackElement* PokerPlayersStackInfo::GetTop() const
//{
//	return _model.TopElement; 
//}

shared_ptr<PokerPlayersStackElement> PokerPlayersStackInfo::GetTop() const
{
    return _model.TopElement;
}

bool PokerPlayersStackInfo::IsEmpty() const
{
	return _model.TopElement == nullptr;
}

/*Class*/
const PokerPlayersStackInfo& PokerPlayersStack::GetInfo() const
{
	return _info;
}

PokerPlayersStackController& PokerPlayersStack::GetController()
{
	return _controller;
}