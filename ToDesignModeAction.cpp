#include "ToDesignModeAction.h"
#include "Grid.h"
#include "Input.h"
#include "Output.h"
#include "ApplicationManager.h"
#include "Player.h"
#include"NewGameAction.h"
ToDesignModeAction::ToDesignModeAction(ApplicationManager* pApp): Action(pApp) {

}
void ToDesignModeAction::ReadActionParameters() {

}
void ToDesignModeAction::Execute() {
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();   //34an n3mel print w updatye el status bar

	pOut->CreateDesignModeToolBar();   // bn8yr el plaeyr tool bar l design tool bar

	NewGameAction newGame(pManager);   // aknha new game
	newGame.Execute();

	pGrid->SetEndGame(true);           
	pOut->ClearStatusBar();

}
ToDesignModeAction::~ToDesignModeAction()
{
}