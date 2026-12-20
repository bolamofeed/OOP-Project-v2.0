#include "AddCardAction.h"

#include "Input.h"
#include "Output.h"
#include "CardOne.h"
#include "CardTwo.h"
#include "CardThree.h"
#include "CardFour.h"
#include "CardFive.h"
#include "CardSix.h"

AddCardAction::AddCardAction(ApplicationManager *pApp) : Action(pApp)
{
	// Initializes the pManager pointer of Action with the passed pointer
}

AddCardAction::~AddCardAction()
{
}
void AddCardAction::CancelAction() {
	Grid* pGrid = pManager->GetGrid();
	pGrid->GetOutput()->Delete_Cancel();
	pGrid->PrintErrorMessage("Add Card action is cancelled. Click to continue...");
	pGrid->GetOutput()->ClearStatusBar();
}
//Complete the function with all Card validation : DONE
void AddCardAction::getValidCell(CellPosition& pos)
{
	// Get pointers to Input / Output interfaces from Grid
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();


	bool valid = false;
	pOut->PrintMessage("Click on a cell to place the card, or press Cancel...");
	while (!valid)
	{
		int x = -1; int y = -1;
		pIn->GetPointClicked(x, y);
		pos = CellPosition::GetCellPositionFromXY(x, y);
		if (pIn->IsCancel(x, y))  // lw cancel hy return w msh hy3ml haga
		{
			CancelAction();
			pos = CellPosition();
			return;
		}
		
		if (!pos.IsValidCell()) 
		{
			pGrid->PrintErrorMessage("Error: Card cannot be placed out of the grid! Click on another cell Or Cancel the action by pressing the Cancel Icon ...");
			continue;
		}

		if (pos.GetCellNum() == 1 || pos.GetCellNum() == 99) //checks lw el cell 1 or 99
		{
			pGrid->PrintErrorMessage("Error: Card cannot be placed in this cell! Click on another cell Or Cancel the action by pressing the Cancel Icon ...");
			continue;
		}
		if (pGrid->HasElevator(pos)) //checks if there is an elivator
		{

			pGrid->PrintErrorMessage("Error: Card cannot be placed as the cell has an elevator! Click on another cell Or Cancel the action by pressing the Cancel Icon ...");
			continue;
		}
		if (pGrid->HasCard(pos)) //checks if there is a card 
		{

			pGrid->PrintErrorMessage("Error: Card cannot be placed as there is another card in the cell! Click on another cell Or Cancel the action by pressing the Cancel Icon ...");
			continue;
		}

		valid = true;

	}


}
void AddCardAction::ReadActionParameters()
{
	///TODO: Implement this function as mentioned in the guideline steps (numbered below) below: DOne


	// == Here are some guideline steps (numbered below) to implement this function ==

	// 1- Get a Pointer to the Input / Output Interfaces

	// 2- Read a correct "cardPosition" parameter (its cell position) and set its data member, of course you have to use AddCardAction::getValidCell()


	// 3- Read a correct "cardNumber" parameter and set its data member

	// 4- Clear status bar

	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();
	pOut->Create_Cancel(); // btzhr ashan lw ayez a cancel fl execute

	getValidCell(cardPosition);
	if (!cardPosition.IsValidCell())
	{
		return;
	}

	pOut->Delete_Cancel();
	pOut->PrintMessage("Type a card number (1 - 13)");
	cardNumber = pIn->GetInteger(pOut);

	while (cardNumber < 1 || cardNumber > 13) // ashan range el cards mn 1-13
	{
		pGrid->PrintErrorMessage("Error: Invalid card number! Enter a number between 1 and 13. Click to continue...");
		
		pOut->PrintMessage("Type a card number (1 - 13)");
		cardNumber = pIn->GetInteger(pOut);
	}

	pOut->ClearStatusBar();
}

void AddCardAction::Execute() 
{

	
	///TODO: Implement this function as mentioned in the guideline steps (numbered below) below: Done


	// == Here are some guideline steps (numbered below) to implement this function ==

	// 1- The first line of any Action Execution is to read its parameter first


	ReadActionParameters(); // bya5od el action mn el user
	if (!cardPosition.IsValidCell())  // not valid msh hy execute
	{
		return;
	}
	
	// 2- Switch case on cardNumber data member and create the appropriate card object type
	Card * pCard = NULL; // will point to the card object type
	switch (cardNumber)  // bya5od mn 1 l 6 
	{
	case 1:
		pCard = new CardOne(cardPosition);
		break;
	case 2:
		pCard = new CardTwo(cardPosition);
		break;
	case 3:
		pCard = new CardThree(cardPosition);
		break;
	case 4:
		pCard = new CardFour(cardPosition);
		break;
	case 5:
		pCard = new CardFive(cardPosition);
		break;
	case 6:
		pCard = new CardSix(cardPosition);
		break;


		// A- Add the remaining cases

	}

	// 3- if pCard is correctly set in the switch case (i.e. if pCard is pointing to an object -- NOT NULL)
	if (pCard)
	{
		// A- We get a pointer to the Grid from the ApplicationManager
		Grid* pGrid = pManager->GetGrid();
		// B- Make the "pCard" reads its card parameters: ReadCardParameters(), It is virtual and depends on the card type
		pCard->ReadCardParameters(pGrid);
		// C- Add the card object to the GameObject of its Cell:
		pGrid->AddObjectToCell(pCard);

		
	}

	// Here, the card is created and added to the GameObject of its Cell, so we finished executing the AddCardAction

}

