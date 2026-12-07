#pragma once
#include <cstdlib>
#include <ctime>
#include "Row.h"
#include "IScreen.h"

class Game
{
public:
	Game(IScreen* newScreen) 
	{
		screen = newScreen;
		ballInHand = '\0';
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

	//fill row
	void FillRow(int amount) 
	{
		for (int i = 0; i < amount; i++)		
		{
			char newColor = GetRandomColor();		//get a random color and save it in new color
			row.AddAtTail(newColor);				//add it at the end of the row
			
		}
	}

	void DebugPrint()
	{
		row.PrintForward();
	}

	void StartGame() 
	{
		screen->ShowTitle();
		FillRow(8);
		ballInHand = GetRandomColor();
	}

	void PlayTurn() {
		screen->ShowRow(row);
		screen->ShowBallInHand(ballInHand);
		int position = screen->AskPosition(row.GetCount());
		row.Insert(position, ballInHand);
	}

private:
	Row row;
	IScreen* screen;
	char ballInHand;

	static const int MinGroupSize = 3;		//how many balls of the same color are needed to delete a group
	static const int MaxRowSize = 20;		//how many balls can be in row 
};
