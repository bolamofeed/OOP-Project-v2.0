#pragma once
#include "Action.h"
class NewGameAction :
    public Action
{
public:
    NewGameAction(ApplicationManager* pApp);
    void ReadActionParameters();
    void Execute();
    virtual ~NewGameAction();

};
