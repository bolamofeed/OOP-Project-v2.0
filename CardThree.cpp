#include "CardThree.h"

CardThree::CardThree(const CellPosition& pos) : Card(pos, 3)
{
}

CardThree::~CardThree()
{
}

void CardThree::ReadCardParameters(Grid* pGrid) {} //m4 m7tag parameters 34an el value sabta

void CardThree::Apply(Grid* pGrid, Player* pPlayer)
{
	pGrid->PrintErrorMessage("You have reached Card 3: You will lose your next 2 turns. Click to continue ...");
	pPlayer->SetSkipTurns(pPlayer->GetSkipTurns() + 2); //b5sem doren mn el player
}

void CardThree::Save(ofstream& OutFile)
{
	OutFile << "3" << " " << position.GetCellNum() << endl; //el save format
}

void CardThree::Load(ifstream& InFile)
{
}

void CardThree::Draw(Output* pOut) const
{
	pOut->DrawCell(position, 3); //arsem el card 3la el grid
}