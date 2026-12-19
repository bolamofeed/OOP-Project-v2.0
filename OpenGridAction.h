#pragma once
#include "Action.h"
#include <string>

class OpenGridAction : public Action
{
	std::string fileName;

public:
	OpenGridAction(ApplicationManager* pApp);
	virtual ~OpenGridAction();

	virtual void ReadActionParameters() override;
	virtual void Execute() override;
};