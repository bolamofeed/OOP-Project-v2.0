#include "CardTwo.h"
CardTwo::CardTwo(const CellPosition& pos) : Card(pos,2), walletAmount(0)
{

}

CardTwo::~CardTwo()
{
}

void CardTwo::ReadCardParameters(Grid* pGrid)
{
    Input* pIn = pGrid->GetInput(); //ba5od beha input mn el user
    Output* pOut = pGrid->GetOutput(); 

    pOut->PrintMessage("New CardTwo: Enter amount of coins to add from landing player...");
    walletAmount = pIn->GetInteger(pOut);  //el rkam ely ha5semo mn el wallet bta3et el user

    while (walletAmount <= 0) // to m el vaule 8alat a3mel loop
    {
        pOut->PrintMessage("Invalid amount! Enter a positive integer value...");
        walletAmount = pIn->GetInteger(pOut);
    }

    pOut->ClearStatusBar(); // bndaf el bar ely t7t
}

void CardTwo::Apply(Grid* pGrid, Player* pPlayer)
{
    pGrid->PrintErrorMessage("You have reached Card 2. Click to continue ...");
    int currentWallet = pPlayer->GetWallet();
    pPlayer->SetWallet(currentWallet + walletAmount); // Update el wallet b el value el gdeda
    pGrid->PrintErrorMessage("Card 2 executed: Added " + to_string(walletAmount) + " coins to your wallet.");
}

void CardTwo::Save(ofstream& OutFile)
{
    OutFile << "2" << " " << position.GetCellNum() << " " << walletAmount << endl; // format el ta5zen fi el Save grid

}
void CardTwo::Load(ifstream& InFile)
{
    InFile >> walletAmount; // ely ba5do mn el value ely m7tagha hena
}
void CardTwo::Draw(Output* pOut) const {
    pOut->DrawCell(position, 2); //b call el draw cell b rkam el card
}
