#include "OpenGridAction.h"
#include <fstream>
#include "Input.h"
#include "Output.h"
#include "Grid.h"
#include "ApplicationManager.h"
#include "Elevator.h"
#include "CardOne.h"
#include "CardTwo.h"
#include "CardThree.h"
#include "CardFour.h"
#include "CardFive.h"
#include "CardSix.h"
using namespace std;

OpenGridAction::OpenGridAction(ApplicationManager* pApp) : Action(pApp) {}
OpenGridAction::~OpenGridAction() {}

void OpenGridAction::ReadActionParameters()
{
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();

	pOut->PrintMessage("Enter the file name you want to open : ");
	fileName = pIn->GetSrting(pOut);
	pOut->ClearStatusBar();
}

void OpenGridAction::Execute()
{
	ReadActionParameters();
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();

	ifstream InFile(fileName);
	if (!InFile.is_open())
	{
		pGrid->PrintErrorMessage("Error: Can't open file! Click to continue...");
		return;
	}

	pGrid->ClearGrid();

	//ba5od3dad el elevators
	int NumberOfElevators = 0;
	InFile >> NumberOfElevators;
	//ba3mel array 34an a7ot fiha kol el cells w edit fiha
	Cell* elevatorCells[100] = { nullptr };

	for (int i = 0; i < NumberOfElevators; i++)
	{
		int SourceCellNum = 0, TargetElevatorsNum = 0;
		InFile >> SourceCellNum >> TargetElevatorsNum;

		//b7ot el source elevator
		if (elevatorCells[SourceCellNum] == nullptr)
		{
			Elevator* pSourceElevator = new Elevator(CellPosition(SourceCellNum));
			elevatorCells[SourceCellNum] = pGrid->AddObjectToCell(pSourceElevator);
			pOut->DrawElevator(CellPosition(SourceCellNum));
		}

		Elevator* pSourceElev = dynamic_cast<Elevator*>(elevatorCells[SourceCellNum]->GetGameObject());

		// b7ot el target elevators
		for (int j = 0; j < TargetElevatorsNum; j++)
		{
			int TargetCellNum = 0;
			InFile >> TargetCellNum;

			if (elevatorCells[TargetCellNum] == nullptr)
			{
				Elevator* pTargetElevator = new Elevator(CellPosition(TargetCellNum));
				elevatorCells[TargetCellNum] = pGrid->AddObjectToCell(pTargetElevator);
				pOut->DrawElevator(CellPosition(TargetCellNum));
			}

			if (pSourceElev != nullptr)
			{
				pSourceElev->AddTargetElevatorCell(elevatorCells[TargetCellNum]);
			}
		}
	}
	int NumberOfCards = 0;
	InFile >> NumberOfCards;

	for (int i = 0; i < NumberOfCards; i++)
	{
		int cardNum = 0, cellNum = 0;
		InFile >> cardNum >> cellNum;

		CellPosition pos(cellNum);
		Card* pCard = nullptr;

		switch (cardNum)
		{
		case 1: pCard = new CardOne(pos); break;
		case 2: pCard = new CardTwo(pos); break;
		case 3: pCard = new CardThree(pos); break;
		case 4: pCard = new CardFour(pos); break;
		case 5: pCard = new CardFive(pos); break;
		case 6: pCard = new CardSix(pos); break;
		default: break;
		}

		if (pCard != nullptr)
		{
			pCard->Load(InFile);
			pGrid->AddObjectToCell(pCard);
		}
	}

	InFile.close();
	pGrid->UpdateInterface();
	pOut->PrintMessage("Grid loaded successfully!");
}