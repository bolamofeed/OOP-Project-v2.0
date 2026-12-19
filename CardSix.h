#pragma once
#include "Card.h"
class CardSix :
    public Card
{
    int stepCountBack; // Amount of steps to decrease

public:
    CardSix(const CellPosition& pos);
    virtual ~CardSix();

    virtual void ReadCardParameters(Grid* pGrid) override;
    virtual void Apply(Grid* pGrid, Player* pPlayer) override;

    virtual void Save(ofstream& OutFile) override;
    virtual void Load(ifstream& InFile) override;
    void Draw(Output* pOut) const;
};


