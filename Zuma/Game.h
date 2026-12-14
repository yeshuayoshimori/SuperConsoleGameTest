#pragma once
#include <cstdlib>
#include <ctime>
#include "Row.h"
#include "IScreen.h"


//it has all the rules, what happens in each turn, winning and losing conditions.

class Game
{
public:
	Game(IScreen* newScreen) 
	{
		screen = newScreen;							//initialized with nothing in it
		ballInHand = '\0';							//empty for now. TODO: change it whe we have class ball
		srand(static_cast<unsigned int>(time(0)));	//seed for the random
	}

	~Game() {};

	//use for: fill the row at the begining of the game, give a random color to ballinhand
	char GetRandomColor()	
	{
		const char color[3] = { 'R', 'G', 'B' };
		int number = rand() % 3;
		return color[number];

	}

	//the ball the player is going to throw //can be a rainbow
	char GetNextBall()
	{
		if (rand() % RainbowChance == 0)
		{
			return RainbowBall;
		}
		return GetRandomColor();
	}

	//fill row with a random amount of balls, called once at the start of the game
	void FillRow(int amount) 
	{
		for (int i = 0; i < amount; i++)		
		{
			char newColor = GetRandomColor();		//get a random color and save it in new color
			row.AddAtTail(newColor);				//add it at the end of the row
			
		}
	}

	//for testing prints the row with the arrows
	void DebugPrint()
	{
		row.PrintForward();
	}

	void StartGame() 
	{
		screen->ShowTitle();
		FillRow(4);								
		ballInHand = GetNextBall();                                 //only the ball we input can be a rainbow
		ballsLeft = TotalBalls;										//max number of balls
	}

	void PlayTurn() {
		screen->ShowBallInHand(ballInHand);	
		screen->ShowRow(row);						//the ball the player is about to throw //show ^ below
		int position = screen->AskPosition(row.GetCount());			//ask for the number where the player wants to insert the ball
		row.Insert(position, ballInHand);							//insert the ball in hand into the row in the postiion the player chose
		RemoveGroups(position);										//if the new ball made a group of 3 or more we delete it (and the chain reaction)
		ballInHand = GetNextBall();									//a new ball for the player //GetNextBall for W like in StartGame()

		if(ballsLeft > 0) {											//as lon as there are still balls left
			row.AddAtHead(GetRandomColor());						//the new ball enters row an pushes the row 
			ballsLeft--;											//decrease the amount of balls available
			//RemoveGroups(0);										//commented out because it made bugs //added to row balls could destroy groups
		}

	}

	bool hasLost() 
	{
		return row.GetCount() >= MaxRowSize;
	}

	bool hasWon() {
		return row.GetCount() == 0 && ballsLeft == 0;
	}

	//this is the main loop of the game, keeps going until the winning or losing conditions are met
	void Run() {
		StartGame();
		while (!hasLost() && !hasWon()) {
			PlayTurn();
		}

		screen->ShowRow(row);				//show how the row ended before losing			

		if (hasWon()) {
			screen->ShowWin();
		}
		else {
			screen->ShowLose();
		}
	}

private:
	Row row;
	IScreen* screen;					//is a pointer so game doesn't need to worry about deleting it later, it deletes when main ends
	char ballInHand;
	int ballsLeft;

	static const int MinGroupSize = 3;		//how many balls of the same color are needed to delete a group
	static const int MaxRowSize = 20;		//how many balls can be in row 
	static const int TotalBalls = 4;		//total of balls that are going to enter the row durign the game
	static const char RainbowBall = 'W';	//the special ball, it becomes the color the player needs
	static const int RainbowChance = 8;		//1 in 8 balls is a rainbow

	//check for new groups that can form after deleting a group
	void RemoveGroups(int position) {
		while (true) {
			int left = row.CountSameLeft(position);				//we count left before deleting
			int removed = row.RemoveGroup(position, MinGroupSize);			//saves how many balls were deleted

			if (removed == 0) {									//nothing was deleted so no new groups to check for
				break;
			}
			position = position - left;							//this is were the group deleted started, the ball on the right is now in that position and it might be crrating a new group so we check again
			
		}
	}

};
