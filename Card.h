#pragma once

#include "GameObject.h"
#include "Player.h"

// Base Abstract Class for all Program Cards (Card 1 to Card 13)
class Card : public GameObject
{
protected:
    int cardnum;

public:
    Card(const CellPosition & pos,int num);
    virtual ~Card();
    virtual void ReadCardParameters(Grid * pGrid);
   virtual void Draw(Output* pOut) const = 0;
};
