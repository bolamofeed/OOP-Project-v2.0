#pragma once
#include "Action.h"
#include "CellPosition.h"

class DeleteAction : public Action
{
    CellPosition cellPos;   // the cell the user wants to clear

public:
    DeleteAction(ApplicationManager* pApp);
    void ReadActionParameters();
    void Execute();
    virtual ~DeleteAction();
};