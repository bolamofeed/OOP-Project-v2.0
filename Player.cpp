#include "Player.h"

#include "GameObject.h"
#include"Card.h"


Player::Player(Cell* pCell, int playerNum)
	: stepCount(0), wallet(100), playerNum(playerNum), justRolledDiceNum(0), skipTurns(0)
{
	this->pCell = pCell;
	this->turnCount = 0;
}

void Player::SetSkipTurns(int count)
{
	skipTurns = (count > 0) ? count : 0;
}

int Player::GetSkipTurns() const
{
	return skipTurns;
}
// ====== Setters and Getters ======

void Player::SetCell(Cell * cell)
{
	pCell = cell;
}

Cell* Player::GetCell() const
{
	return pCell;
}

void Player::SetWallet(int wallet)
{
	
	if (wallet >= 0) {
		this->wallet = wallet;
	}
	else {
		this->wallet = 0;
	}
	// Make any needed validations

}
void Player::SetTurnCount(int turns) {
	turnCount = turns;
}
int Player::GetWallet() const
{
	return wallet;
}

int Player::GetTurnCount() const
{
	return turnCount;
}

// ====== Drawing Functions ======

void Player::Draw(Output* pOut) const
{
	color playerColor = UI.PlayerColors[playerNum];
	pOut->DrawPlayer(pCell->GetCellPosition(), playerNum, playerColor);
	


	///TODO: use the appropriate output function to draw the player with "playerColor"

}

void Player::ClearDrawing(Output* pOut) const
{
		if (pCell->HasCard())
		{
			pCell->HasCard()->Draw(pOut);
		}
		else
		{
			pOut->DrawCell(pCell->GetCellPosition(), -1);
		}
	///TODO: use the appropriate output function to draw the player with "cellColor" (to clear it)
}

// ====== Game Functions ======

void Player::Move(Grid* pGrid, int diceNumber)
{
	// 1- Increment the turnCount because calling Move() means that the player has rolled the dice once
	turnCount++;

	// 2- Check the turnCount to know if the wallet recharge turn comes (recharge wallet instead of move)
	if (turnCount >= 4) {
		int new_wallet = wallet + 10 * diceNumber;
		SetWallet(new_wallet);
		SetTurnCount(0);
		if (skipTurns > 0) {
			skipTurns--; // The recharge turn also counts as a lost execution turn
		}
		return;
	}

	// Check if the player is banned / must skip this turn (Card 3)
	if (skipTurns > 0) {
		skipTurns--;
		pGrid->PrintErrorMessage("You lost this turn due to Card 3! Click to continue ...");
		return;
	}

	if (wallet == 0)
	{
		return;
	}

	// 3- Set the justRolledDiceNum with the passed diceNumber
	justRolledDiceNum = diceNumber;

	// 4- Update position
	CellPosition pos = pCell->GetCellPosition();
	pos.AddCellNum(diceNumber);

	// 5- Move player
	pGrid->UpdatePlayerCell(this, pos);

	// 6- Apply() the game object of the reached cell (if any)
	if (pCell->GetGameObject()) {
		GameObject* pGameObj = pCell->GetGameObject();
		pGameObj->Apply(pGrid, this);
	}

	// 7- Check if the player reached the end cell
	CellPosition finalPos = pCell->GetCellPosition();
	stepCount = finalPos.GetCellNum();
	if (stepCount == 99)
	{
		pGrid->SetEndGame(true);
	}
}

void Player::AppendPlayerInfo(string & playersInfo) const
{
	playersInfo += "P" + to_string(playerNum) + "(" ;
	playersInfo += to_string(wallet) + ", ";
	playersInfo += to_string(turnCount) + ")";
}
int Player::GetStepCount()const {
	return stepCount;
}
int Player::GetJustRolledDiceNum()const {
	return justRolledDiceNum;
}
int Player::GetPlayerNum()const {
	return playerNum;
}