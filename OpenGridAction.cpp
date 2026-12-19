#include "OpenGridAction.h"
#include <fstream>
#include "Input.h"
#include "Output.h"
#include "Grid.h"
#include "ApplicationManager.h"
#include "Action.h"
#include"Elevator.h"
using namespace std;
OpenGridAction::OpenGridAction(ApplicationManager* pApp):Action(pApp){}
OpenGridAction::~OpenGridAction() {}
void  OpenGridAction::ReadActionParameters() {
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();
	pOut->PrintMessage("Enter the file name you want to open : ");
	fileName= pIn->GetSrting(pOut);
	pOut->ClearStatusBar();
}
void OpenGridAction::Execute() {
	ReadActionParameters();
	Grid* pGrid = pManager->GetGrid();
	ifstream InFile(fileName);
	if (!InFile.is_open()) {
		pGrid->PrintErrorMessage("Error can't open");
		return;
	}
	pGrid->ClearGrid();
	int NumberOfElevators=0;
	InFile >> NumberOfElevators;
	for (int i = 0; i < NumberOfElevators;i++) {
		int SourceCellNum, TargetElevatorsNum;
		InFile >> SourceCellNum >> TargetElevatorsNum;
		Elevator* pElevator = new Elevator(CellPosition(SourceCellNum));
		for (int j = 0;j < TargetElevatorsNum;j++) {
			int TargetElevatorCellNum;
			InFile >> TargetElevatorCellNum;
			CellPosition* targetPos = new CellPosition(TargetElevatorCellNum);
			Cell* targetCell;
			pElevator->AddTargetElevatorCell(targetCell);
		}
		 
	}
     