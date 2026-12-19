#pragma once

#include "Card.h"

// CardTwo Summary: Deducts coins from the passing GridRunner's wallet.
class CardTwo : public Card
{
    int walletAmount; // Amount of coins to decrease

public:
    CardTwo(const CellPosition& pos);
    virtual ~CardTwo();

    virtual void ReadCardParameters(Grid* pGrid) override;
    virtual void Apply(Grid* pGrid, Player* pPlayer) override;

    virtual void Save(ofstream& OutFile) override;
    virtual void Load(ifstream& InFile) override;
    void Draw(Output* pOut) const;
};
