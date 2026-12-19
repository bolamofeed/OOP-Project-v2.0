#pragma once

#include "Card.h"

// CardFour Summary: Deducts coins from the passing GridRunner's wallet.
class CardFour : public Card
{
    int turnCount; 

public:
    CardFour(const CellPosition& pos);
    virtual ~CardFour();

    virtual void ReadCardParameters(Grid* pGrid) override;
    virtual void Apply(Grid* pGrid, Player* pPlayer) override;

    virtual void Save(ofstream& OutFile) override;
    virtual void Load(ifstream& InFile) override;
    void Draw(Output* pOut) const;
};
