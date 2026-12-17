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
		screen = newScreen;							//the scree we use it to draw and o ask the player
		ballInHand = '\0';							//empty for now, startGame gives the first ball
		srand(static_cast<unsigned int>(time(0)));	//seed for the random
	}

	~Game() {};

	//gives a random color used to fill the row and the enemy balls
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

	//fills row with an amount of random color balls, called once at the start of every game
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

	//gets everything ready for a new game
	void StartGame() 
	{
		while (row.GetCount() > 0)
		{
			row.RemoveFirst();
		}
		FillRow(10);								
		ballInHand = GetNextBall();                                 //only the player's ball can be a rainbow
		ballsLeft = TotalBalls;										//how many balls are going to enter
	}

	//one turn
	void PlayTurn() {
		screen->ShowBallInHand(ballInHand);	
		screen->ShowRow(row);						//the ball the player is about to throw //show ^ below
		int position = screen->AskPosition(row.GetCount());			//ask where the player wants to insert the ball
		row.Insert(position, ballInHand);							//insert the ball in hand into the row in the position the player chose
		RemoveGroups(position);										//if the new ball made a group of 3 or more we delete it (and the chain reaction)
		ballInHand = GetNextBall();									//a new ball for the player it can be a rainbow ball

		if(ballsLeft > 0) {											//as long as there are still balls left
			row.AddAtHead(GetRandomColor());						//the new ball enters row an pushes the row 
			ballsLeft--;											//decrease the amount of balls available
			//RemoveGroups(0);										//commented out because it made bugs //added to row balls could destroy groups
		}

	}

	//lose when the row gets too long
	bool hasLost() 
	{
		return row.GetCount() >= MaxRowSize;
	}
	//win when the row is empty
	bool hasWon() {
		return row.GetCount() == 0 && ballsLeft == 0;
	}

	//one full game, keeps going until winning or losing conditions are met
	void PlayGame() {
		StartGame();
		while (!hasLost() && !hasWon()) {
			PlayTurn();
		}

		screen->ShowRow(row);				//show how the row ended 			

		if (hasWon()) {
			screen->ShowWin();
		}
		else {
			screen->ShowLose();
		}
	}

	//main loop
	void Run() {
		bool wantsToPlay = screen->AskMenu("PLAY");
		while (wantsToPlay) {
			PlayGame();
			wantsToPlay = screen->AskMenu("PLAY AGAIN");
		}
	}

private:
	Row row;
	IScreen* screen;					//is a pointer so game doesn't need to worry about deleting it later, it deletes when main ends
	char ballInHand;
	int ballsLeft;

	static const int MinGroupSize = 3;		//how many balls of the same color are needed to delete a group
	static const int MaxRowSize = 20;		//how many balls can have the row before losing
	static const int TotalBalls = 4;		//total of balls that are going to enter the row during the game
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
			position = position - left;							//this is where the group deleted started, the ball on the right is now in that position and it might be creating a new group so we check again
			
		}
	}

};
