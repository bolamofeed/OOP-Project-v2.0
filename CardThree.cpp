#include "CardThree.h"

CardThree::CardThree(const CellPosition& pos) : Card(pos, 3)
{
}

CardThree::~CardThree()
{
}

void CardThree::ReadCardParameters(Grid* pGrid) {}

void CardThree::Apply(Grid* pGrid, Player* pPlayer)
{
	pGrid->PrintErrorMessage("You have reached Card 3: You will lose your next 2 turns. Click to continue ...");
	pPlayer->SetSkipTurns(pPlayer->GetSkipTurns() + 2);
}

void CardThree::Save(ofstream& OutFile)
{
	OutFile << "3" << " " << position.GetCellNum() << endl;
}

void CardThree::Load(ifstream& InFile)
{
}

void CardThree::Draw(Output* pOut) const
{
	pOut->DrawCell(position, 3);
}