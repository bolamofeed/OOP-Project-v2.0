#pragma once
#include "Card.h"
class CardFive :
    public Card
{
    int stepCount;
public:
    CardFive(const CellPosition& pos);
    virtual void ReadCardParameters(Grid* pGrid) override;
    virtual void Apply(Grid* pGrid, Player* pPlayer) override;

    virtual void Save(ofstream& OutFile) override;
    virtual void Load(ifstream& InFile) override;
    virtual ~CardFive();
    void Draw(Output* pOut) const;
};

