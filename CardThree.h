#pragma once

#include "Card.h"

// CardThree Summary: Deducts coins from the passing GridRunner's wallet.
class CardThree : public Card
{
    int turnCount; 

public:
    CardThree(const CellPosition& pos);
    virtual ~CardThree();

    virtual void ReadCardParameters(Grid* pGrid) override;
    virtual void Apply(Grid* pGrid, Player* pPlayer) override;

    virtual void Save(ofstream& OutFile) override;
    virtual void Load(ifstream& InFile) override;
    void Draw(Output* pOut) const;
};
