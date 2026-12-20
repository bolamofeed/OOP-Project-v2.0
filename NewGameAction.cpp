#include "NewGameAction.h"
#include"ApplicationManager.h"
#include"Input.h"
#include"Grid.h"
#include"Player.h"
#include"Output.h"
#include <fstream>
#include"Elevator.h"
#include"CellPosition.h"
NewGameAction::NewGameAction(ApplicationManager* pApp):Action(pApp) {

}


void NewGameAction::ReadActionParameters(){

}
void NewGameAction::Execute() {
	Grid* pGrid = pManager->GetGrid();
	CellPosition start(1);
	Output* pOut = pGrid->GetOutput();
	for (int i = 0;i < MaxPlayerCount;i++) {
		Player* p = pGrid->GetPlayerFromIndex(i);
		if (p) {
			p->SetWallet(100);
			p->SetTurnCount(0);
			pGrid->UpdatePlayerCell(p, start);
		}
	}
	for (int v = 0; v < NumVerticalCells; v++) {
		for (int h = 0; h < NumHorizontalCells; h++) {
			CellPosition pos(v, h);
			Elevator* pElev = pGrid->HasElevator(pos);
			if (pElev)
				pElev->Draw(pOut);
		}
	}
	pGrid->ResetCurrentPlayer();
	pGrid->SetEndGame(false);
	pGrid->UpdateInterface();
}
NewGameAction::~NewGameAction() {

}

