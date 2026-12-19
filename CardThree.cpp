#include "CardThree.h"
CardThree::CardThree(const CellPosition& pos) : Card(pos,3), turnCount(0)
{

}

CardThree::~CardThree()
{
}

void CardThree::ReadCardParameters(Grid* pGrid) {}

void CardThree::Apply(Grid* pGrid, Player* pPlayer)
{
    pGrid->PrintErrorMessage("You have reached Card 3. Click to continue ...");
    int turnCount = pPlayer->GetTurnCount();
    pPlayer->SetTurnCount(turnCount - 2);//TODO : 3ayzen n3raf function f el player tzbat el ban bta3 el doren 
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
