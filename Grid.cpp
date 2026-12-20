#include "Grid.h"
#include "Cell.h"
#include "GameObject.h"
#include "Elevator.h"
#include "Card.h"
#include "Player.h"


Grid::Grid(Input * pIn, Output * pOut) : pIn(pIn), pOut(pOut), currPlayerNumber(0), Clipboard(NULL), endGame(false)
{
    for (int i = NumVerticalCells - 1; i >= 0; i--) //3lashan ncreate el cells
    {
        for (int j = 0; j < NumHorizontalCells; j++)
        {
            CellList[i][j] = new Cell(i, j);
        }
    }

    for (int i = 0; i < MaxPlayerCount; i++) //3lashan ncreate el players
    {
        PlayerList[i] = new Player(CellList[NumVerticalCells - 1][0], i);
        PlayerList[i]->Draw(pOut);
    }
    UpdateInterface(); //btersem el grid kolaha l awel mara
}

Cell* Grid::AddObjectToCell(GameObject * pNewObject)
{
    if (pNewObject == NULL)
        return NULL; //byetcheck law fi object(card aw elevator) asasan

    CellPosition pos = pNewObject->GetPosition();
    if (!pos.IsValidCell())
        return NULL; //byetcheck law el cell di valid

    Cell* pCell = CellList[pos.VCell()][pos.HCell()];
    if (pCell->GetGameObject() != NULL)
        return NULL; //byetcheck law el cell occupied

    pCell->SetGameObject(pNewObject);
    pNewObject->SetCell(pCell); //law kol el conditions et7a2a2et hay add el object da fel cell
    return pCell;
}

void Grid::RemoveObjectFromCell(const CellPosition & pos)
{
    if (pos.IsValidCell()) //check law el cell di tmam gowa el grid
    {
        CellList[pos.VCell()][pos.HCell()]->SetGameObject(NULL); //btfind el cell w bt5aly el object pointer Null
    }
}

void Grid::UpdatePlayerCell(Player* player, const CellPosition& newPosition)
{
    if (player == NULL || !newPosition.IsValidCell())
        return; //law missing player aw el cell msh fi el grid

    player->ClearDrawing(pOut); //sheel el player mn el cell 3an taree2 enaha bteresem cell/card fo2 el player
    
    Cell* newCell = CellList[newPosition.VCell()][newPosition.HCell()]; 
    player->SetCell(newCell); //find the new cell w bt5aly player ypoint at it
    
    for (int i = 0; i < NumVerticalCells; i++)
        for (int j = 0; j < NumHorizontalCells; j++) {
            CellList[i][j]->DrawElevator(pOut); //erasing eli 7asal fi el first line momken yemsa7 elevator fa ersemo tany
        }

    for (int i = 0; i < MaxPlayerCount; i++) { //draw el players tany on top
        PlayerList[i]->Draw(pOut);
    }      
}

Input* Grid::GetInput() const { return pIn; }
Output* Grid::GetOutput() const { return pOut; }

void Grid::SetClipboard(Card * card) { Clipboard = card; }
Card* Grid::GetClipboard() const { return Clipboard; }

void Grid::SetEndGame(bool endGame) { this->endGame = endGame; }
bool Grid::GetEndGame() const { return endGame; }

void Grid::AdvanceCurrentPlayer()
{
    currPlayerNumber = (currPlayerNumber + 1) % MaxPlayerCount; //bt2olak meen next player (turn)
}

Player* Grid::GetCurrentPlayer() const
{
    return PlayerList[currPlayerNumber];
}

Player* Grid::GetPlayerFromIndex(int playerNum) const{
    if (playerNum >= 0 && playerNum < MaxPlayerCount)
        return PlayerList[playerNum];
    return NULL;
}
void Grid::ResetCurrentPlayer() {
    currPlayerNumber = 0; // ma3mola lel NewGameAction btreset el game turn counter l player 0
}

void Grid::ClearGrid() {
    for (int i = NumVerticalCells - 1; i >= 0; i--) {
        for (int j = 0; j < NumHorizontalCells; j++) {
            GameObject* pObj = CellList[i][j]->GetGameObject();
            if (pObj != NULL) {
                delete pObj; //fady kol 7aga w delete kol 7aga
                CellList[i][j]->SetGameObject(NULL);
            }
        }
    }
}

Elevator* Grid::HasElevator(const CellPosition& pos) const {
    if (!pos.IsValidCell())
        return NULL;
    return CellList[pos.VCell()][pos.HCell()]->HasElevator();
}

Card* Grid::HasCard(const CellPosition& pos) const {
    if (!pos.IsValidCell())
        return NULL;

    return CellList[pos.VCell()][pos.HCell()]->HasCard();
}

void Grid::SaveAll(ofstream & OutFile, ObjectType ObT)
{
    for (int i = NumVerticalCells - 1; i >= 0; i--)
    {
        for (int j = 0; j < NumHorizontalCells; j++)
        {
            switch (ObT)
            {
            case ELEVATOR:
            {
                Elevator* pObj = dynamic_cast<Elevator*>(CellList[i][j]->GetGameObject());
                if (pObj)
                {
                    pObj->Save(OutFile);
                }
                break;
            }
            case CARD:
            {
                Card* pObj = dynamic_cast<Card*>(CellList[i][j]->GetGameObject());
                if (pObj)
                {
                    pObj->Save(OutFile);
                }
                break;
            }
            default:
                break;
            }
        }
    }
}

Elevator* Grid::GetNextElevator(const CellPosition & position)
{
    int startH = position.HCell() +1; //+1 3lashan yebda2 mn el row eli fo2eh
    for (int i = position.VCell(); i >= 0; i--) //scans l7ad row 0 fo2
    {
        for (int j = startH; j < NumHorizontalCells; j++) //scans l7ad a5er row right
        {
            GameObject* pObj = CellList[i][j]->GetGameObject();
            Elevator* pElevator = dynamic_cast<Elevator*>(pObj); //check law el pObj Elevator
            if (pElevator) return pElevator;
        }
        startH = 0;
    }
    return NULL;
}

void Grid::UpdateInterface() const
{
    if (UI.InterfaceMode == MODE_DESIGN)
    {
        for (int i = NumVerticalCells - 1; i >= 0; i--)
        {
            for (int j = 0; j < NumHorizontalCells; j++)
            {
                CellList[i][j]->DrawCellOrCard(pOut);
            }
        }

        for (int i = NumVerticalCells - 1; i >= 0; i--)
        {
            for (int j = 0; j < NumHorizontalCells; j++)
            {
                CellList[i][j]->DrawElevator(pOut);
            }
        }

        for (int i = 0; i < MaxPlayerCount; i++)
        {
            PlayerList[i]->Draw(pOut);
        }
    }
    else
    {
        for (int i = 0; i < MaxPlayerCount; i++)      
        {                                             
            PlayerList[i]->Draw(pOut);                
        }
        string playersInfo = "";
        for (int i = 0; i < MaxPlayerCount; i++)
        {
            PlayerList[i]->AppendPlayerInfo(playersInfo);
            if (i < MaxPlayerCount - 1) playersInfo += ", ";
        }
        playersInfo += " | Turn = P" + to_string(currPlayerNumber);
        pOut->PrintPlayersInfo(playersInfo);
    }
}

void Grid::PrintErrorMessage(string msg)
{
    pOut->PrintMessage(msg);
    int x, y;
    pIn->GetPointClicked(x, y);
    pOut->ClearStatusBar();
}
GameObject* Grid::GetGameObject(const CellPosition& position)
{
    if (!position.IsValidCell())
        return nullptr;
    return CellList[position.VCell()][position.HCell()]->GetGameObject();
}
Grid::~Grid()
{
    
    ClearGrid(); //delete el game objects

    for (int i = NumVerticalCells - 1; i >= 0; i--) //delete el cells
    {
        for (int j = 0; j < NumHorizontalCells; j++)
        {
            delete CellList[i][j];
        }
    }

    for (int i = 0; i < MaxPlayerCount; i++) //delete el players
    {
        delete PlayerList[i];
    }
}
