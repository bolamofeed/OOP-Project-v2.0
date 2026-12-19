#include "NewGameAction.h"
#include"ApplicationManager.h"
#include"Input.h"
#include"Grid.h"
#include"Player.h"
#include"Output.h"
#include <fstream>
NewGameAction::NewGameAction(ApplicationManager* pApp):Action(pApp) {

}


void NewGameAction::ReadActionParameters(){

}
void NewGameAction::Execute() {
	Grid* pGrid = pManager->GetGrid();
	CellPosition start(1);
	for (int i = 0;i < MaxPlayerCount;i++) {
		Player* p = pGrid->GetPlayerFromIndex(i);
		if (p) {
			p->SetWallet(100);
			p->SetTurnCount(0);
			pGrid->UpdatePlayerCell(p, start);
		}
	}
	pGrid->ResetCurrentPlayer();
	pGrid->SetEndGame(false);
	pGrid->UpdateInterface();
}
NewGameAction::~NewGameAction() {

}

