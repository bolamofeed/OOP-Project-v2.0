#include "SaveGridAction.h"
#include"Grid.h"
#include"input.h"
#include"Output.h"
#include <fstream>
#include"DEFS.h"
SaveGridAction::SaveGridAction(ApplicationManager* pApp):Action(pApp){}
SaveGridAction::~SaveGridAction() {}
void SaveGridAction::ReadActionParameters() {
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();
	pOut->PrintMessage("Enter filename to save grid : ");
	filename = pIn->GetSrting(pOut);
}
void SaveGridAction::Execute() {
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();

	ReadActionParameters();
	std::ofstream OutFile(filename);
	if (!OutFile.is_open()) {
		pGrid->PrintErrorMessage("Error: Could not open file for saving. Click to continue...");
		return;
	}
	int numElevators = 0;
	int numCards = 0;

	for (int i = 0; i < NumVerticalCells; i++)
	{
		for (int j = 0; j < NumHorizontalCells; j++)
		{
			CellPosition pos(i, j);
			if (pGrid->HasElevator(pos) != NULL)
				numElevators++;
			if (pGrid->HasCard(pos) != NULL)
				numCards++;
		}
	}
	OutFile << numElevators <<"\n";
	pGrid->SaveAll(OutFile, ELEVATOR);
	OutFile << numCards << "\n";
	pGrid->SaveAll(OutFile, CARD);
	OutFile.close();
	pOut->PrintMessage("Grid saved successfully!");
}
