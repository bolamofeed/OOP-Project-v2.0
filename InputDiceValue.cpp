	#include "InputDiceValue.h"
	#include "Output.h"
	#include "Input.h"
	#include "Grid.h"
	#include "Player.h"
	InputDiceValue::InputDiceValue(ApplicationManager* pApp) :Action(pApp) {
		diceValue = 0;
		pPlayer = NULL;
	}
	void InputDiceValue::ReadActionParameters() {
		Grid* pGrid = pManager->GetGrid();
		Output* pOut = pGrid->GetOutput();
		Input* pIn = pGrid->GetInput();
		pOut->PrintMessage("Input the value of dice you want: ");
		bool valid = false;
		while (!valid) {
			diceValue = pIn->GetInteger(pOut);
			if (diceValue >= 1 && diceValue <= 6) {
				valid = true;
			}
			else {
				pOut->PrintMessage("Enter Valid Dice Value...");
			}
		}
		pPlayer = pGrid->GetCurrentPlayer();
	}
	void InputDiceValue::Execute() {
		ReadActionParameters();
		Grid* pGrid = pManager->GetGrid();
		Output* pOut = pGrid->GetOutput();
		if (pGrid->GetEndGame()) {
			pGrid->PrintErrorMessage("The Game has ended! Click to continue...");
			return;
		}
		int currentWallet = pPlayer->GetWallet();
		if (5 * diceValue <= currentWallet) {
			pPlayer->SetWallet(currentWallet - 5 * diceValue);
			pPlayer->Move(pGrid, diceValue);
			pGrid->AdvanceCurrentPlayer();
		}
		else {
			pGrid->PrintErrorMessage("Not enough coins for this dice value! Click to continue...");
			return;
		}
	}
	InputDiceValue::~InputDiceValue() {}