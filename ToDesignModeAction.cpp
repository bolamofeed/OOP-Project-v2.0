#include "ToDesignModeAction.h"
#include "Grid.h"
#include "Input.h"
#include "Output.h"
#include "ApplicationManager.h"
#include "Player.h"
ToDesignModeAction::ToDesignModeAction(ApplicationManager* pApp): Action(pApp) {

}
void ToDesignModeAction::ReadActionParameters() {

}
void ToDesignModeAction::Execute() {
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	pOut->CreateDesignModeToolBar();
	Player* pPlayer;
	pGrid->SetEndGame(true);
	for (int i = 0; i <MaxPlayerCount ;i++) {
		pPlayer = pGrid->GetPlayerFromIndex(i);
		pPlayer->ClearDrawing(pOut);
	}
	pGrid->UpdateInterface();
}
ToDesignModeAction::~ToDesignModeAction()
{
}