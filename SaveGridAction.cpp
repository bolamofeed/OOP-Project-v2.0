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
	filename = pIn->GetSrting(pOut); //bya5od esm el file mn el user
}
void SaveGridAction::Execute() {
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();

	ReadActionParameters(); //byndh el function ashan ye2ra esm el file
	std::ofstream OutFile(filename); //object mn el ofstream ashan nktb feh el grid
	if (!OutFile.is_open()) //bycheck lw el file el sa7 mafto7 
	{
		pGrid->PrintErrorMessage("Error: Could not open file for saving. Click to continue...");
		return;
	}
	int numElevators = 0;
	int numCards = 0;

	for (int i = 0; i < NumVerticalCells; i++) //by3d el elevators w el cards ashan ytb3hom zy ely fl document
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
