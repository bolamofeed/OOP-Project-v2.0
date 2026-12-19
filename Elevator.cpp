#include "Elevator.h"
#include "Player.h"
#include <cstdlib>

Elevator::Elevator(const CellPosition& elevatorPos)
    : GameObject(elevatorPos)
{
    targetElevatorsCells = new Cell* [4];
    actualNumofConnectedElevators = 0;
    gameObjectCell = NULL;
} 

Elevator::~Elevator()
{
    delete[]targetElevatorsCells;
}

void Elevator::Draw(Output* pOut) const
{
    pOut->DrawElevator(gameObjectCell->GetCellPosition());
}

//TODO:DONE for Each elevator in the target elevators add the other Connected Elevators to the target elevator cells
void Elevator::formElevatorsGroup()
{
    for (int i = 0; i < actualNumofConnectedElevators; i++) {
        Cell* pTargetCell = targetElevatorsCells[i];
        if (pTargetCell) {
            Elevator* pTargetElevator = dynamic_cast<Elevator*>(pTargetCell->GetGameObject());

            if (pTargetElevator) {
                pTargetElevator->AddTargetElevatorCell(gameObjectCell);

                for (int j = 0; j < actualNumofConnectedElevators; j++) {
                    if (j != i)
                    {
                        pTargetElevator->AddTargetElevatorCell(targetElevatorsCells[j]);
                    }
                }
            }
        }
    }
}

void Elevator::Apply(Grid* pGrid, Player* pPlayer)
{
    ///TODO:DONE Implement this function as mentioned in the guideline steps (numbered below) below
    // Check Elevator Rules in phase 1 Document 
    // 
    // == Here are some guideline steps (numbered below) to implement this function ==

    // 1- Print a message "You have reached a Elevator. Click to continue ..." and wait mouse click

    // 2- Apply the Elevator's effect by moving the player to the exit elevator Cell Position
    //  --> Randomly pick one connected exit elevator
    //  --> Apply Downward Bypass Fee Rule (20 coins) if the player has coins >= 20, if he refuses
    //      to apply the rule or he does not have enough coins, move him to the downward exit elevator.
    //  --> Apply the actual Mmvement to the chosen exit elevator cell grid.
    //
    // Review the "pGrid" functions and decide which function can be used for that

    Output* pOut = pGrid->GetOutput();
    Input* pIn = pGrid->GetInput();
    pGrid->PrintErrorMessage("You have reached a Elevator.Click to continue ...");

    if (actualNumofConnectedElevators == 0)
        return;

    int randomIndex = rand() % actualNumofConnectedElevators;
    Cell* pExitCell = targetElevatorsCells[randomIndex];
    CellPosition exitPos = pExitCell->GetCellPosition();
    CellPosition currentPos = position;

    if (exitPos.GetCellNum() < currentPos.GetCellNum()) { //law el elevator haynazelak
        if (pPlayer->GetWallet() >= 20) { //law ma3ah 20 coins or more ye2dar eno yedfa3 w mayenzelsh
            pOut->PrintMessage("Downward Elevator selected! Pay 20 coins to cancel move and stay? (y/n):"); //ask el user law nawy yedfa3
            string response = pIn->GetSrting(pOut);
            pOut->ClearStatusBar();
            if (response == "y" || response == "Y") {
                pPlayer->SetWallet(pPlayer->GetWallet() - 20);
                pOut->PrintMessage("Bypass fee paid! Move canceled. Click to continue...");
                int x, y;
                pIn->GetPointClicked(x, y);
                pOut->ClearStatusBar();
                return; //el8y w 5alek fi makanak
            }
        }
    }
    pGrid->UpdatePlayerCell(pPlayer, exitPos); //law hatetla3 fo2 ba2a
}

int Elevator::getActualNumofConnectedElevators() const
{
    return actualNumofConnectedElevators;
}

const Cell* const* Elevator::getTargetElevatorsCells() const
{
    return targetElevatorsCells;
}

//TODO:DONE Complete all other class functions
void Elevator::Save(ofstream& OutFile) {
    OutFile << position.GetCellNum() << " " << actualNumofConnectedElevators;

    for (int i = 0; i < actualNumofConnectedElevators; i++) {
        if (targetElevatorsCells[i] != NULL) {
            OutFile << " " << targetElevatorsCells[i]->GetCellPosition().GetCellNum();
        }
    }
    OutFile << endl;
}

void Elevator::Load(ifstream& InFile) {
    InFile >> actualNumofConnectedElevators;
}
void Elevator::AddTargetElevatorCell(Cell* c)
{
    if (c == NULL || c == gameObjectCell)
        return;

    for (int i = 0; i < actualNumofConnectedElevators; i++)
    {
        if (targetElevatorsCells[i] == c)
            return;
    }

    if (actualNumofConnectedElevators < 4)
    {
        targetElevatorsCells[actualNumofConnectedElevators] = c;
        actualNumofConnectedElevators++;
    }
}