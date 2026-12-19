#include "Card.h"

Card::Card(const CellPosition & pos,int num) : GameObject(pos),cardnum(num)
{
}

Card::~Card()
{
}

void Card::ReadCardParameters(Grid* pGrid){}