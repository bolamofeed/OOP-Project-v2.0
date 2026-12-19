#include "CardSix.h"
CardSix::CardSix(const CellPosition & pos):Card(pos,6),stepCountBack(0){}
CardSix::~CardSix(){}
void CardSix::ReadCardParameters(Grid* pGrid) {
    Input* pIn = pGrid->GetInput();
    Output* pOut = pGrid->GetOutput();

    pOut->PrintMessage("New CardSix: Enter amount of steps to move the landing player backwards...");
    stepCountBack = pIn->GetInteger(pOut);

    while (stepCountBack <= 0)
    {
        pOut->PrintMessage("Invalid number! Enter a positive integer value...");
        stepCountBack = pIn->GetInteger(pOut);
    }

    pOut->ClearStatusBar();
}
void CardSix::Apply(Grid* pGrid, Player* pPlayer) {
    pGrid->PrintErrorMessage("You have reached Card 6. Click to continue ...");
    pPlayer->Move(pGrid, -stepCountBack);
    pGrid->PrintErrorMessage("Card 6 executed: Player is moved backwards by " + to_string(stepCountBack) + " steps.");
}
void CardSix::Save(ofstream& OutFile)
{
    OutFile << "6" << " " << position.GetCellNum() << " " << stepCountBack << endl;

}
void CardSix::Load(ifstream& InFile)
{
    InFile >> stepCountBack;
}
void CardSix::Draw(Output* pOut) const {
    pOut->DrawCell(position, 6);
}
