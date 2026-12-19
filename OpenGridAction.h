#pragma once
#include "Action.h"
#include <string>
using namespace std;

class OpenGridAction :
    public Action
{
    string fileName;
public:
    OpenGridAction(ApplicationManager* pApp);
    virtual ~OpenGridAction();
    void ReadActionParameters();
    void Execute();

};

