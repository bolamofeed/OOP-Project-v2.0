#include "CardFive.h"
CardFive::CardFive(const CellPosition & pos):Card(pos,5),stepCount(0){}
CardFive::~CardFive(){}
void CardFive::Draw(Output* pOut) const {
    pOut->DrawCell(position, 5);
}
void CardFive::ReadCardParameters(Grid* pGrid) {
    Input* pIn = pGrid->GetInput();
    Output* pOut = pGrid->GetOutput();
    pOut->PrintMessage("New CardFive: Enter the steps count to move the landing player with");
    stepCount = pIn->GetInteger(pOut); //bya5od input mn el user eh el steps zy yzwdo
    while (stepCount <= 0) //mynf3sh el steps negative fa yfdl ytl3lo error l7d ma yd5l rkm positive
    {
        pOut->PrintMessage("Invalid number! Enter a positive integer value...");
        stepCount = pIn->GetInteger(pOut);
    }
    pOut->ClearStatusBar();

}
void CardFive::Apply(Grid* pGrid,Player* pPlayer) {
    pGrid->PrintErrorMessage("You have reached Card 5. Click to continue ...");
    pPlayer->Move(pGrid, stepCount);
    pGrid->PrintErrorMessage("Card 5 executed: Moved the player by" + to_string(stepCount) + " steps.");
}
void CardFive::Save(ofstream& OutFile)
{
    OutFile << "5" << " " << position.GetCellNum() << " " << stepCount << endl;

}
void CardFive::Load(ifstream& InFile)
{
    InFile >> stepCount;
}