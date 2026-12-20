#include "RollDiceAction.h"

#include "Grid.h"
#include "Player.h"
#include <cstdlib>
#include <ctime>

#include <time.h> // used to in srand to generate random numbers with different seed

RollDiceAction::RollDiceAction(ApplicationManager *pApp) : Action(pApp)
{
}

void RollDiceAction::ReadActionParameters()
{
	// no parameters to read from user
}

void RollDiceAction::Execute()
{	
	///TODO:DONE Implement this function as mentioned in the guideline steps (numbered below) below
	// == Here are some guideline steps (numbered below) to implement this function ==
	// 1- Check if the Game is ended (Use the GetEndGame() function of pGrid), if yes, make the appropriate action
	// -- If not ended, do the following --:
	// 2- Generate a random number from 1 to 6 --> This step is done for you
	// 3- Get the "current" player from pGrid
	// 4- Move the currentPlayer using function Move of class player
	// 5- Advance the current player number of pGrid
	// NOTE: the above guidelines are the main ones but not a complete set (You may need to add more steps).


    Grid* pGrid = pManager->GetGrid();
    if (pGrid->GetEndGame())
    {
        pGrid->PrintErrorMessage("The game has ended. Start a new game. Click to continue...");
        return;
    }

    static bool seeded = false;
    if (!seeded) {
        srand((unsigned)time(NULL));
        seeded = true;
    }

    int diceNumber = 1 + rand() % 6;
    Player* pPlayer = pGrid->GetCurrentPlayer();
    pPlayer->Move(pGrid, diceNumber);
    pGrid->AdvanceCurrentPlayer();

    Player* next = pGrid->GetCurrentPlayer();
    if (next->GetCell()->GetCellPosition().GetCellNum() == 99)
    {
        Player* winner = NULL;
        for (int i = 0; i < MaxPlayerCount; i++)
        {
            Player* p = pGrid->GetPlayerFromIndex(i);
            if (p->GetCell()->GetCellPosition().GetCellNum() != 99)
                continue;

            if (winner == NULL|| p->GetWallet() > winner->GetWallet() || (p->GetWallet() == winner->GetWallet() && p->GetStepCount() < winner->GetStepCount())) //checks lw fe etnen weslo m3 b3d men floso aktr aw men el step count bta3o a2l
                winner = p;
        }

        pGrid->SetEndGame(true);
        pGrid->PrintErrorMessage("Game over! Player " + to_string(winner->GetPlayerNum()) + " wins. Click to continue...");
    }
    
}

    


RollDiceAction::~RollDiceAction()
{
}
