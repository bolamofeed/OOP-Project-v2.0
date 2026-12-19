#include "DeleteAction.h"
#include "ApplicationManager.h"
#include "Input.h"
#include "Grid.h"
#include "Output.h"

DeleteAction::DeleteAction(ApplicationManager* pApp) : Action(pApp)
{
}

void DeleteAction::ReadActionParameters()
{
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();

	pOut->PrintMessage("Delete Game Object: click on the cell to delete its object");
	int x = -1, y = -1;
	pIn->GetPointClicked(x, y);
	cellPos = CellPosition::GetCellPositionFromXY(x, y);
	pOut->ClearStatusBar();
}

void DeleteAction::Execute()
{
	ReadActionParameters();

	Grid* pGrid = pManager->GetGrid();

	if (!cellPos.IsValidCell())
	{
		pGrid->PrintErrorMessage("Error: Invalid cell! Click to continue ...");
		return;
	}

	if (!pGrid->GetGameObject(cellPos))
	{
		pGrid->PrintErrorMessage("Error: This cell has no game object! Click to continue ...");
		return;
	}

	pGrid->RemoveObjectFromCell(cellPos);

	pGrid->UpdateInterface();
	pGrid->GetOutput()->PrintMessage("Game object deleted");
}

DeleteAction::~DeleteAction()
{
}