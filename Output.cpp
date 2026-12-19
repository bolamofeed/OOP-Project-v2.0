#include "Output.h"
#include "Input.h"
#include<iostream>
using namespace std;

Output::Output()
{
	UI.InterfaceMode = MODE_DESIGN;

	UI.StatusBarHeight = 60;
	UI.ToolBarHeight = 55;
	UI.MenuItemWidth = 55;

	UI.width = 1210; 
	UI.height = 610; 
	UI.wx = 20;
	UI.wy = 20;

	UI.CellWidth = (UI.width / NumHorizontalCells) -1;
	UI.CellHeight = (UI.height - UI.ToolBarHeight - UI.StatusBarHeight) / NumVerticalCells;

	// Dark Cyberpunk Theme Palette
	UI.MsgColor = GOLD;
	UI.PlayerInfoColor = GOLD;
	

	UI.ToolBarColor = MINECRAFT;
	UI.StatusBarColor = MINECRAFT;
	

	UI.GridLineColor = NAVY;
	

	UI.CellColor_NoCard = CORNFLOWERBLUE;
	UI.CellColor_NoCard2 = BEIGE;
	
	UI.CellNumFont = 12;
	UI.CellNumColor = SNOW;
	

	UI.CellColor_HasCard = MAROON;
	
	UI.CardNumFont = 24;
	UI.CardNumColor = BLACK;
	



	UI.ElevatorXOffset = UI.CellWidth - 10;
	UI.ElevatorYOffset = UI.CellHeight-5;

	// 4 Netrunner Avatar Colors
	UI.PlayerColors[0] = NAVY;
	
	UI.PlayerColors[1] = RED;
	UI.PlayerColors[2] = BLUEVIOLET;
	UI.PlayerColors[3] = ORANGE;


	pWind = CreateWind(UI.width, UI.height, UI.wx, UI.wy); 
	pWind->ChangeTitle("GridRunner Mainframe");

	CreateDesignModeToolBar();
	ClearGridArea();
	ClearStatusBar();
}

window* Output::CreateWind(int w, int h, int x, int y) const
{ 
	return new window(w, h, x, y);
}

Input* Output::CreateInput() const
{
	return new Input(pWind);
}

//TODO:DONE

int Output::GetCellStartX(const CellPosition & cellPos) const
{
	int x=0;
	x = cellPos.HCell();
	x = x * UI.CellWidth;
	return x;
}

//TODO:DONE

int Output::GetCellStartY(const CellPosition & cellPos) const
{
	int x=0;
	x = cellPos.VCell();
	x = x * UI.CellHeight + UI.ToolBarHeight;
	return x;
}

//TODO:DONE

void Output::DrawCardNumber(const CellPosition & cellPos, int cardNum) const
{
	if (cardNum >= 1 && cardNum <= 13) {
		pWind->SetPen(UI.CardNumColor);
		pWind->SetFont(UI.CardNumFont, BOLD | ITALICIZED, MODERN);
		int w_Num, h_Num;
		pWind->GetIntegerSize(w_Num, h_Num, cardNum);
		int x = GetCellStartX(cellPos) + (UI.CellWidth - w_Num) / 2;
		int y = GetCellStartY(cellPos) + (UI.CellHeight - h_Num) / 2;
		pWind->DrawImage("images\\card.jpg",GetCellStartX(cellPos), GetCellStartY(cellPos), UI.CellWidth, UI.CellHeight);
		pWind->DrawInteger(x, y, cardNum);
	}
	
}

void Output::ClearToolBar() const
{
	pWind->SetPen(UI.ToolBarColor, 1);
	pWind->SetBrush(UI.ToolBarColor);
	pWind->DrawRectangle(0, 0, UI.width, UI.ToolBarHeight);
}

void Output::ClearStatusBar() const
{
	pWind->SetPen(UI.StatusBarColor, 1);
	pWind->SetBrush(UI.StatusBarColor);
	pWind->DrawRectangle(0, UI.height - UI.StatusBarHeight, UI.width, UI.height);
}

void Output::ClearGridArea() const
{
	for (int i = 0; i < NumVerticalCells; i++)
	{
		for (int j = 0; j < NumHorizontalCells; j++) 
		{
			CellPosition cellPos(i, j);
			DrawCell(cellPos);
		}
	}
}

//TODO:DONE

void Output::CreateDesignModeToolBar() const
{
	UI.InterfaceMode = MODE_DESIGN;
	ClearToolBar();

	string MenuItemImages[DESIGN_ITM_COUNT];

	MenuItemImages[ITM_EXIT] = "images\\Menu_Exit.jpg";
	MenuItemImages[ITM_SWITCH_TO_PLAY_MODE] = "images\\Menu_SwitchToGame.jpg";
	MenuItemImages[ITM_ADD_ELEVATOR] = "images\\Menu_Elevator.jpg";
	MenuItemImages[ITM_ADD_CARD] = "images\\Menu_Card.jpg";
	MenuItemImages[ITM_COPY_CARD] = "images\\Menu_Copy.jpg";
	MenuItemImages[ITM_CUT_CARD] = "images\\Menu_Cut.jpg";
	MenuItemImages[ITM_PASTE_CARD] = "images\\Menu_Paste.jpg";
	MenuItemImages[ITM_EDIT_CARD] = "images\\Menu_Edit.jpg";
	MenuItemImages[ITM_DELETE_GAME_OBJ] = "images\\Menu_Delete.jpg";
	MenuItemImages[ITM_SAVE_GRID] = "images\\Menu_Save.jpg";
	MenuItemImages[ITM_OPEN_GRID] = "images\\Menu_Open.jpg";
	

	for(int i = 0; i < DESIGN_ITM_COUNT; i++)
		pWind->DrawImage(MenuItemImages[i], i * UI.MenuItemWidth, 0, UI.MenuItemWidth, UI.ToolBarHeight);
}

//TODO:DONE

void Output::CreatePlayModeToolBar() const
{
	UI.InterfaceMode = MODE_PLAY;
	ClearToolBar();

	string MenuItemImages[PLAY_ITM_COUNT];

	MenuItemImages[ITM_SWITCH_TO_DESIGN_MODE] = "images\\Menu_SwitchToGrid.jpg";
	MenuItemImages[ITM_EXIT_PLAY] = "images\\Menu_Exit.jpg";
	MenuItemImages[ITM_ROLL_DICE] = "images\\Menu_Dice.jpg";
	MenuItemImages[ITM_INPUT_DICE_VALUE] = "images\\Menu_Input.jpg";
	MenuItemImages[ITM_NEW_GAME] = "images\\Menu_New.jpg";
	

	for(int i = 0; i < PLAY_ITM_COUNT; i++)
		pWind->DrawImage(MenuItemImages[i], i * UI.MenuItemWidth, 0, UI.MenuItemWidth, UI.ToolBarHeight);
}

void Output::PrintMessage(string msg) const	
{
	ClearStatusBar();
	pWind->SetPen(UI.MsgColor);
	pWind->SetFont(16, BOLD, BY_NAME, "Consolas");   
	pWind->DrawString(10, UI.height - (int)(UI.StatusBarHeight / 1.4), msg);
}

//TODO:DONE

void Output::PrintPlayersInfo(string info)
{
	int infoX = 11 * UI.MenuItemWidth;

	
	pWind->SetPen(UI.ToolBarColor, 1);
	pWind->SetBrush(UI.ToolBarColor);
	pWind->DrawRectangle(infoX, 0, UI.width, UI.ToolBarHeight);

	pWind->SetPen(UI.PlayerInfoColor);
	pWind->SetFont(16, BOLD, BY_NAME, "Consolas");
	pWind->DrawString(infoX, 15, info);
	
}

void Output::DrawCell(const CellPosition & cellPos, int cardNum) const
{
	int cellNum = cellPos.GetCellNum();
	int cellStartX = GetCellStartX(cellPos);
	int cellStartY = GetCellStartY(cellPos);

	pWind->SetPen(UI.GridLineColor, 1);
	if (cardNum == -1) {
		if (cellNum % 2 == 0)
			pWind->DrawImage("images\\mc.jpg", cellStartX, cellStartY, UI.CellWidth, UI.CellHeight);
		else pWind->DrawImage("images\\mc1.jpg", cellStartX, cellStartY, UI.CellWidth, UI.CellHeight);
	}
		
	
	else
		pWind->SetBrush(UI.CellColor_HasCard);

	//pWind->DrawRectangle(cellStartX, cellStartY, cellStartX + UI.CellWidth, cellStartY + UI.CellHeight);
	
	pWind->SetPen(UI.CellNumColor);
	pWind->SetFont(UI.CellNumFont, BOLD, BY_NAME, "Consolas");

	int w = 0, h = 0;
	pWind->GetIntegerSize(w, h, cellNum);

	int x = cellStartX + (UI.CellWidth - w - 3);
	int y = cellStartY + (UI.CellHeight - h - 3);

	pWind->DrawInteger(x, y, cellNum);

	//TODO uncomment the code: DONE
	if (cardNum != -1)
		DrawCardNumber(cellPos, cardNum);
	

}
//TODO DrawPlayer as small circle: DONE

void Output::DrawPlayer(const CellPosition & cellPos, int playerNum, color playerColor) const
{
	pWind->SetPen(playerColor);
	pWind->SetBrush(playerColor);
	int r = 8;

	if (playerNum==0) {
		pWind->DrawCircle(GetCellStartX(cellPos)+10, GetCellStartY(cellPos)+15, r, FILLED);
	}
	else if (playerNum == 1) {
		pWind->DrawCircle(GetCellStartX(cellPos)+12+2*r, GetCellStartY(cellPos)+15, r, FILLED);
	}
	else if (playerNum == 2) {
		pWind->DrawCircle(GetCellStartX(cellPos) + 10, GetCellStartY(cellPos) + 17 + 2*r, r, FILLED);
	}
	else if (playerNum == 3) {
		pWind->DrawCircle(GetCellStartX(cellPos) + 12 + 2 * r, GetCellStartY(cellPos) + 17+ 2*r, r, FILLED);
	}


}

//TODO DrawElevator using an image: DONE

void Output::DrawElevator(const CellPosition & elevCell) const
{
	string Elevator="images\\Menu_elevator.jpg";
	pWind->DrawImage(Elevator, GetCellStartX(elevCell) + UI.ElevatorXOffset, GetCellStartY(elevCell)-(UI.ElevatorYOffset), UI.CellWidth - 2 * UI.ElevatorXOffset, UI.ElevatorYOffset);
}
void Output::Create_Cancel() {
	pWind->DrawImage("images\\Menu_Exit.jpg" , DESIGN_ITM_COUNT * UI.MenuItemWidth, 0, UI.MenuItemWidth, UI.ToolBarHeight);
}
void Output::Delete_Cancel() {
	pWind->SetPen(UI.ToolBarColor, 1);
	pWind->SetBrush(UI.ToolBarColor);
	pWind->DrawRectangle((DESIGN_ITM_COUNT) * UI.MenuItemWidth, 0, (DESIGN_ITM_COUNT + 1) * UI.MenuItemWidth, UI.ToolBarHeight);
	

}

Output::~Output()
{
	delete pWind;
}
