#include "CellPosition.h"
#include "UI_Info.h"

CellPosition::CellPosition () 
{
	vCell = -1; 
	hCell = -1; 
}

CellPosition::CellPosition(int v, int h) // old contsructor msh hnst5dmo
{ 
	vCell = -1; 
	hCell = -1; 

	SetVCell(v);
	SetHCell(h);
}
CellPosition CellPosition::GetCellPositionFromXY(int x, int y)
{
	CellPosition pos;
	if (y >= UI.ToolBarHeight && y <= (UI.height - UI.StatusBarHeight))
	{
		int v = (y - UI.ToolBarHeight) / UI.CellHeight;
		int h = x / UI.CellWidth;
		pos.SetVCell(v);
		pos.SetHCell(h);
	}
	return pos;
}

//new
//CellPosition::CellPosition(int x, int y)
//{
//
//	if (y >= UI.ToolBarHeight && y <= (UI.height - UI.StatusBarHeight))
//	{
//		int v = (y - UI.ToolBarHeight) / UI.CellHeight;
//		int h = x / UI.CellWidth;
//
//		SetVCell(v);
//		SetHCell(h);
//	}
//}
//new
CellPosition::CellPosition(const CellPosition& other)
{
	this->SetHCell(other.hCell);
	this->SetVCell(other.vCell);
}

CellPosition::CellPosition (int cellNum)
{
	(*this) = GetCellPositionFromNum(cellNum);
}

//TODO:DONE
bool CellPosition::SetVCell(int v) 
{
	if (v >= 0 && v <= 8) {
		vCell = v;
		return true;
	}
	return false;
	
	
}

//TODO:DONE

bool CellPosition::SetHCell(int h) 
{
	if (h >= 0 && h <= 10) {
		hCell = h;
		return true;
	}
	return false;
	
	
}

int CellPosition::VCell() const 
{
	return vCell;
}

int CellPosition::HCell() const 
{
	return hCell;
}

//TODO:DONE

bool CellPosition::IsValidCell() const 
{
	if(vCell>=0&&vCell<=8&&hCell>=0&&hCell<=10)
	return true;
	return false;
}

int CellPosition::GetCellNum() const
{
	return GetCellNumFromPosition(*this);
}

//TODO:DONE

int CellPosition::GetCellNumFromPosition(const CellPosition & cellPosition)
{
	int x=0;
	x = (8 - cellPosition.VCell()) * 11 + cellPosition.HCell() + 1;
	return x;
}

//TODO:DONE

CellPosition CellPosition::GetCellPositionFromNum(int cellNum)
{
	if (cellNum < 1 || cellNum>99)return CellPosition();
	CellPosition cellPos(0, 0);
	int horiz = (cellNum - 1) % 11;
	cellPos.SetVCell(8 - ((cellNum - horiz -1) / 11));
	cellPos.SetHCell(horiz);
	return cellPos;
}

//TODO:DONE

void CellPosition::AddCellNum (int addedNum)
{
	addedNum += GetCellNumFromPosition(*this);
	if (addedNum > 99)addedNum = 99;
	CellPosition newCell = GetCellPositionFromNum(addedNum);
	vCell = newCell.VCell();
	hCell = newCell.HCell();

	
}
