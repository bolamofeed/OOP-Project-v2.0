#ifndef DEFS_H
#define DEFS_H

#include "CMUgraphicsLib\CMUgraphics.h"

// Global constants and action definitions for GridRunners Phase 1
//TODO:Done
enum ActionType // Supported user actions
{
	// [1] Actions of Design Mode
	ADD_ELEVATOR,	// Add Elevator Action (replaces Ladder) 
	ADD_CARD,       // Add Program Card Action (Cards 1 - 13) 
	COPY_CARD,      // Copies a card to the clipboard 
	CUT_CARD,       // Cut a card to the clipboard 
	PASTE_CARD,     // Paste the card in the clipboard to the destination cell 
	EDIT_CARD,      // Edit the card values in the cell 
	DELETE_GAME_OBJ, // Delete the game object in the cell 
	SAVE_GRID,       // Saving information of the designed grid 
	OPEN_GRID,       // Open a saved grid from a file and re-drawing it
	EXIT,			// Exit Application
	TO_PLAY_MODE,	// Switch to Mainframe Play Mode
	CANCEL,


	// [2] Actions of Play Mode
	ROLL_DICE,		// Roll Execution Dice
	INPUT_DICE_VALUE,  // Insert a value from 1 to 6 instead of rolling the dice
	NEW_GAME,          // Ending the current game and start a new one
	TO_DESIGN_MODE,	// Switch back to Design Mode

	// [3] Navigation / Click Areas
	
	EMPTY,			// Toolbar empty space
	GRID_AREA,		// Mainframe Grid Click Area
	STATUS,   // Status Bar Click Area
};
enum ObjectType
{
	ELEVATOR,
	CARD
};

#endif
