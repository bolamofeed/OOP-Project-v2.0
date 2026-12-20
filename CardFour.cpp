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
	pGrid->PrintErrorMessage("You have reached Card 4: You get an extra turn! Click to continue ...");
	for (int i = 0; i < MaxPlayerCount - 1; i++)
	{
		pGrid->AdvanceCurrentPlayer(); //skip eldor bta3 ba2y el players w arg3 lel kan byl3ab delwa2ty
	}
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
