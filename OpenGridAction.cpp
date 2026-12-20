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

	if (fileName.empty())
		return;    // lw dost enter mn8er m akteb 7aga

	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();

	ifstream InFile(fileName);
	if (!InFile.is_open())
	{
		pGrid->PrintErrorMessage("Error: Can't open file! Click to continue..."); //lw m3rf4 yfta7 a3mel return
		return;
	}

	pGrid->ClearGrid(); //bmsa7 ely kan mwgod 34an nbda2 3la ndafa

	//ba5od 3dad el elevators
	int NumberOfElevators = 0;
	if (!(InFile >> NumberOfElevators) || NumberOfElevators < 0)
	{
		InFile.close();
		pGrid->PrintErrorMessage("Error: Invalid file format! Click to continue...");
		return;
	}

	//ba3mel array 34an a7ot fiha kol el cells w edit fiha
	Cell* elevatorCells[100] = { nullptr };

	for (int i = 0; i < NumberOfElevators; i++)
	{
		int SourceCellNum = 0, TargetElevatorsNum = 0;
		if (!(InFile >> SourceCellNum >> TargetElevatorsNum))
			break;

		if (SourceCellNum < 1 || SourceCellNum > 99)
			continue;

		//b7ot el source elevator
		if (elevatorCells[SourceCellNum] == nullptr)
		{
			Elevator* pSourceElevator = new Elevator(CellPosition(SourceCellNum));
			elevatorCells[SourceCellNum] = pGrid->AddObjectToCell(pSourceElevator);
		}

		if (elevatorCells[SourceCellNum] == nullptr)
			continue;

		Elevator* pSourceElev = dynamic_cast<Elevator*>(elevatorCells[SourceCellNum]->GetGameObject());

		// b7ot el target elevators
		for (int j = 0; j < TargetElevatorsNum; j++)
		{
			int TargetCellNum = 0;
			if (!(InFile >> TargetCellNum)) //BA5OD RKAM EL CELL ELY FIHA EL TARGET ELEVATOR
				break;

			if (TargetCellNum < 1 || TargetCellNum > 99) //34AN EL LOGIC
				continue;

			if (elevatorCells[TargetCellNum] == nullptr)
			{
				Elevator* pTargetElevator = new Elevator(CellPosition(TargetCellNum));
				elevatorCells[TargetCellNum] = pGrid->AddObjectToCell(pTargetElevator);
			}

			if (pSourceElev != nullptr && elevatorCells[TargetCellNum] != nullptr)
			{
				pSourceElev->AddTargetElevatorCell(elevatorCells[TargetCellNum]);
			}
		}
	}

	int NumberOfCards = 0; // Badef el cards
	if (!(InFile >> NumberOfCards) || NumberOfCards < 0)
		NumberOfCards = 0;

	for (int i = 0; i < NumberOfCards; i++)
	{
		int cardNum = 0, cellNum = 0;
		if (!(InFile >> cardNum >> cellNum))
			break;

		CellPosition pos(cellNum);
		Card* pCard = nullptr;

		switch (cardNum) // cases ll cards 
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