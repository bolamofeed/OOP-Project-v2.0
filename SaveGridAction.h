#pragma once
#include "Action.h"
#include<string>
using namespace std;
class SaveGridAction :
    public Action
{
    string filename;
public:
    SaveGridAction(ApplicationManager* pApp);
    void ReadActionParameters();
    void Execute();
    virtual ~SaveGridAction();
};

