#pragma once
#include "Action.h"
class ToDesignModeAction :
    public Action
{
public:
    ToDesignModeAction(ApplicationManager* pApp);
    void ReadActionParameters();
    void Execute();
    virtual ~ToDesignModeAction();
};

