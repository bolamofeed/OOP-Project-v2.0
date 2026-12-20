#include "AddElevatorAction.h"

#include "Input.h"
#include "Output.h"
#include "Elevator.h"
#include "Grid.h"

AddElevatorAction::AddElevatorAction(ApplicationManager *pApp) : Action(pApp)
{
    // Initializes the pManager pointer of Action via base class constructor
    actualNumberOftargetPositions = 0;
}

AddElevatorAction::~AddElevatorAction()
{
}
void AddElevatorAction::CancelAction()
{
    Grid* pGrid = pManager->GetGrid();
    pGrid->GetOutput()->Delete_Cancel();
    pGrid->PrintErrorMessage("Add Elevator action cancelled. Click to continue...");
    pGrid->GetOutput()->ClearStatusBar();
}
//TODO Complete the function, it gets a valid cell for the source or the target elevator :DONE
void AddElevatorAction::getValidCell(CellPosition& pos,bool isTargetCellElevator)
{
    // Get pointers to Input / Output interfaces from Grid
    Grid* pGrid = pManager->GetGrid();
    Output* pOut = pGrid->GetOutput();
    Input* pIn = pGrid->GetInput();
    bool valid = false;
    while (!valid)// BAD5OL EL LOOP L7D M ALA2Y KEMA S7
    {

        int x = -1; int y = -1;
        pIn->GetPointClicked(x,y);
        if (pIn->IsCancel(x,y))   //CHECK LW DOST CANCEL
        {
            pos = CellPosition();
            CancelAction();
            return;
        }
        pos = CellPosition::GetCellPositionFromXY(x, y);
    
        //General Validation
        if (!pos.IsValidCell())
        {
            pGrid->PrintErrorMessage("Error: Elevator cannot be placed out of the grid! Click on another cell Or Cancel the action by pressing the Cancel Icon ...");
            continue;
        }

        //Validation of target the same start cell
        if (isTargetCellElevator)
        {
            // Target Validation: Cannot target itself   // MYNF34 ATNEN 3LA B3D
            if (startPos.GetCellNum() == pos.GetCellNum()) {
                pGrid->PrintErrorMessage("Error: Elevator cannot target its own source cell! Click on another cell Or Cancel the action by pressing the Cancel Icon ...");
                continue;
            }
            
        }
        // Validate Row Restriction Rule: Source Cell cannot be on Row 1 (Cells 1-11) or Row 9 (Cells 89-99)
        // Vertical cell index vCell is 0-indexed (Row 0 is top / Row 8 is bottom)
        if (pos.GetCellNum() <= 11 || pos.GetCellNum() >= 89) {
            pGrid->PrintErrorMessage("Error: Elevator cannot be placed at first or last row! Click on another cell Or Cancel the action by pressing the Cancel Icon ...");
            continue;
       }

        // Validate Cell Restriction Rule: : Cell cannot be Start Cell (1) or End Cell (99)
       //*************M3MALTHA4 34AN 1 W 99 MWGODEN F EL RANGE AWEL ROW W A5ER ROW************

        //Check if it contains another GameObject
        if (pGrid->HasCard(pos) || pGrid->HasElevator(pos)) {
            pGrid->PrintErrorMessage("Error: Elevator cannot be placed on another Game Object! Click on another cell Or Cancel the action by pressing the Cancel Icon ...");
            continue;
        }
        valid = true;
    }
}




//TODO complete the function :DONE
void AddElevatorAction::ReadActionParameters()

{    // Get pointers to Input / Output interfaces from Grid
    Grid* pGrid = pManager->GetGrid();
    Output* pOut = pGrid->GetOutput();
    Input* pIn = pGrid->GetInput();
    // 1. Read a correct source cell position
    pOut->PrintMessage("New Elevator: Click on its Source Cell...");
    pOut->Create_Cancel();
    CellPosition pos;
    getValidCell(pos,false);
    
    if (!pos.IsValidCell()) {
        return;
    }
    startPos = pos;
    // 2. Read a correct number of connected exit target elevators (1 to 4)
    pOut->PrintMessage("Enter number of connected target exit elevators (1 to 4):");
    int numTargets = 0;
    bool valid = false;
    while (!valid)   //BGEB VALUE MAZBOTA L3DAD EL ELEVATORS
    {
       
        numTargets= pIn->GetInteger(pOut);
        if (numTargets < 1 || numTargets>4) {
            pGrid->PrintErrorMessage("Error: Target Elevators must be from 1 to 4! Type another number Or Cancel the action by pressing the Cancel Icon ...");
            continue;
        }
        actualNumberOftargetPositions = numTargets;
        valid = true;
    }
  
    // 3. Read a correct target cell position for each elevator
    for (int i = 0; i < numTargets; ++i)   //BGEB EL MKAN BTA3 EL TARGETS
    {
        pOut->PrintMessage("Click on Target Exit Elevator #" + to_string(i + 1) + "...");
        CellPosition targetPos;
        getValidCell(targetPos,true);
        if (!targetPos.IsValidCell()) {
            actualNumberOftargetPositions = 0;
            return;
        }
        targetPositions[i]=targetPos;
    }

    // Clear status bar after reading inputs
    pOut->Delete_Cancel();
    pOut->ClearStatusBar();
}

// Execute the action
void AddElevatorAction::Execute() 
{
    // 1. Read parameters first
    ReadActionParameters();
    if (actualNumberOftargetPositions == 0) {
        return;
    }

    // 2. Create Source Elevator object and Target Elevator objects with parameters read
    Elevator* pSourceElevator = new Elevator(startPos);
    Elevator ** pTargetElevators= new Elevator*[4];
    for (int i = 0; i < actualNumberOftargetPositions; i++)
    {
        pTargetElevators[i] = new Elevator(targetPositions[i]);
    }

    
    //3. Add them to cells in grid and assign them to the Source Elevator
    Grid* pGrid = pManager->GetGrid();
    pGrid->AddObjectToCell(pSourceElevator);

    for (int i = 0; i < actualNumberOftargetPositions; i++)
    {
        Cell* TargetCell= pGrid->AddObjectToCell(pTargetElevators[i]);
        pSourceElevator->AddTargetElevatorCell(TargetCell);
    }
    //4.Form the elevator group
    pSourceElevator->formElevatorsGroup();
    delete[] pTargetElevators;
}
