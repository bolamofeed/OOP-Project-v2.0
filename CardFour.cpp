#include "CardFour.h"
CardFour::CardFour(const CellPosition& pos) : Card(pos,4), turnCount(0)
{

}

CardFour::~CardFour()
{
}

void CardFour::ReadCardParameters(Grid* pGrid) {}

void CardFour::Apply(Grid* pGrid, Player* pPlayer)
{
    //pGrid->PrintErrorMessage("You have reached Card 4. Click to continue ...");
    int turnCount = pPlayer->GetTurnCount();
    pPlayer->SetTurnCount(turnCount + 1);
    pGrid->PrintErrorMessage("Card 4 executed: Added 1 Turn to your Turns.");
}

void CardFour::Save(ofstream& OutFile)
{
    OutFile << "4" << " " << position.GetCellNum() << endl;

}
void CardFour::Load(ifstream& InFile)
{
}
void CardFour::Draw(Output* pOut) const {
    pOut->DrawCell(position, 4);
}
