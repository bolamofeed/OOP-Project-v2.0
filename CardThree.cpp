#include "CardThree.h"
CardThree::CardThree(const CellPosition& pos) : Card(pos), turnCount(0)
{

}

CardThree::~CardThree()
{
}

void CardThree::ReadCardParameters(Grid* pGrid)
{
    Input* pIn = pGrid->GetInput();
    Output* pOut = pGrid->GetOutput();

    pOut->PrintMessage("New CardThree: Enter amount of coins to deduct from landing player...");
    turnCount = pIn->GetInteger(pOut);

    while (turnCount <= 0)
    {
        pOut->PrintMessage("Invalid amount! Enter a positive integer value...");
        turnCount = pIn->GetInteger(pOut);
    }

    pOut->ClearStatusBar();
}

void CardThree::Apply(Grid* pGrid, Player* pPlayer)
{
    pGrid->PrintErrorMessage("You have reached Card 3. Click to continue ...");
    int turnCount = pPlayer->GetTurnCount();
    pPlayer->SetWallet(turnCount - 2);
    pGrid->PrintErrorMessage("Card 3 executed: Deducted 2 Turns from your Turns.");
}

void CardThree::Save(ofstream& OutFile)
{
    OutFile << "3" << " " << position.GetCellNum() << " " << turnCount << endl;

}
void CardThree::Load(ifstream& InFile)
{
    InFile >> turnCount;
}
void CardThree::Draw(Output* pOut) const {
    pOut->DrawCell(position, 3);
}
