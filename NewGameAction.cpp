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
	CellPosition start(1); //by5ls el cell position resetted to the first cell
	Output* pOut = pGrid->GetOutput();
	for (int i = 0;i < MaxPlayerCount;i++) {
		Player* p = pGrid->GetPlayerFromIndex(i); //reset mkan w flos kol player
		if (p) {
			p->SetWallet(100); //reset el wallet
			p->SetTurnCount(0); //reset turncounts
			pGrid->UpdatePlayerCell(p, start); //byrg3o l awl cell
		}
	}
	for (int i = 0; i < NumVerticalCells; i++) // by3dy 3l vertical cells
	{
		for (int j = 0; j < NumHorizontalCells; j++) // by3dy 3l horizontal cells
		{
			CellPosition pos(i, j);
			Elevator* pElev = pGrid->HasElevator(pos);
			if (pElev) //lw kan mwgod elevator byrsmo
			{
				pElev->Draw(pOut);
			}
		}
	}
	pGrid->ResetCurrentPlayer();
	pGrid->SetEndGame(false);
	pGrid->UpdateInterface();
}
NewGameAction::~NewGameAction() {

}

