#pragma once
#include "Action.h"
#include "ApplicationManager.h"
#include "Player.h"
class InputDiceValue :
    public Action
{
    int diceValue;
    Player* pPlayer;
public:
    InputDiceValue(ApplicationManager* pApp);
    virtual ~InputDiceValue();
    virtual void ReadActionParameters();
    virtual void Execute();

};

