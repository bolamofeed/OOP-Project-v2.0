#pragma once
#include "Action.h"
#include "CellPosition.h"

class EditAction : public Action
{
    CellPosition cardPos;

public:
    EditAction(ApplicationManager* pApp);
    virtual void ReadActionParameters();
    virtual void Execute();
    virtual ~EditAction();
};