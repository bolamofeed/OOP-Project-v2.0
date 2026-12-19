#include "EditAction.h"
#include "ApplicationManager.h"
#include "Input.h"
#include "Output.h"
#include "Grid.h"
#include "Card.h"

EditAction::EditAction(ApplicationManager* pApp) : Action(pApp)
{
}

void EditAction::ReadActionParameters()
{
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();

	pOut->PrintMessage("Click on the card you want to edit...");
	cardPos = pIn->GetCellClicked();
	pOut->ClearStatusBar();
}

void EditAction::Execute()
{
	ReadActionParameters();

	Grid* pGrid = pManager->GetGrid();

	if (!cardPos.IsValidCell())
	{
		pGrid->PrintErrorMessage("Error: Invalid cell! Click to continue...");
		return;
	}

	Card* pCard = dynamic_cast<Card*>(pGrid->GetGameObject(cardPos));
	if (!pCard)
	{
		pGrid->PrintErrorMessage("Error: The selected cell does not contain a card! Click to continue...");
		return;
	}

	// 3. Call the card's virtual ReadCardParameters to let the user enter new values
	pCard->ReadCardParameters(pGrid);

	pGrid->UpdateInterface();
}

EditAction::~EditAction()
{
}