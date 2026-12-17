#pragma once
#include "Row.h"
#include <string>

class IScreen
{
public:
	virtual ~IScreen() {}

	virtual int AskPosition(int maxPosition) = 0;	//the position to insert ball
	virtual void ShowRow(const Row& row) = 0;		//we pass row as reference cuz we deleted the copy constructor
	virtual void ShowBallInHand(char color) = 0;	//Show th ball the player is about to throw
	virtual void ShowTitle() = 0;					//is going to show the game name
	virtual void ShowWin() = 0;						//show the win screen
	virtual void ShowLose() = 0;					//show the win screen
	virtual bool AskMenu(std::string playText) = 0;   //show the play and exit buttons
	
};
