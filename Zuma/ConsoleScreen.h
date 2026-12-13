#pragma once
#include "IScreen.h"
#include "Utility.h"
#include <cstdlib>	

class ConsoleScreen : public IScreen
{
public:
	int AskPosition(int maxPosition) override          //Now handles the ^ drawing as well
	{
		int position = 0;								//where the arrow starts
		bool firstDraw = true;
		while (true)
		{
			if (!firstDraw)								//first time game draws the row //the next times it does it again
			{
				ClearScreen();
				ShowBallInHand(currentBall);
				ShowRow(*currentRow);
			}
			firstDraw = false;
			//drawing the arrow under the row
			for (int i = 0; i <= maxPosition; i++)
			{
				if (i == position)
				{
					LOG("  ^");
				}
				else
				{
					LOG("   "); 						//no ^
				}
			}
			LOG_LN("");

			LOG("a = left, d = right, w = insert: ");
			char key;
			if (!(std::cin >> key))						//the input was closed
			{
				break;
			}

			if ((key == 'a' || key == 'A') && position > 0)
			{
				position--;
			}
			else if ((key == 'd' || key == 'D') && position < maxPosition)
			{
				position++;
			}
			else if (key == 'w' || key == 'W')
			{
				break;
			}
		}
		return position;
	}

	void ShowRow(const Row& row) override
	{
		currentRow = &row;		 		//remember it so we can draw it again
		
		LOG_LN("");
		//print the indexes so the player can decide where to insert
		for (int i = 0; i <= row.GetCount(); i++) {
			if (i < 10) {
				LOG("  " << i);
			}
			else
			{
				LOG(" " << i);
			}
		}
		LOG_LN("");

		//print the color in that index
		for (int i = 0; i < row.GetCount(); i++) {
			LOG("  " << row.GetColorAt(i));
		}
		LOG_LN("");
	}

	void ShowBallInHand(char color) override
	{
		currentBall = color;							//remember for drawing it again

		LOG_LN("Ball in hand color: " << color);
	}

	void ShowTitle() override
	{
		LOG_LN("=== Zuma ===");
		LOG_LN("Move the arrow with a AND d and insert the ball with w");
	}

	void ShowWin() override
	{
		LOG_LN("You Won!");
	}

	void ShowLose() override
	{
		LOG_LN("Game Over");
	}

	private: //Handling showing after enter the indexes and balls
		const Row* currentRow = nullptr;					//the last row shown
		char currentBall = '\0';							//the last ball to insert shown

		void ClearScreen()
		{
	#ifdef _WIN32
			system("cls");
	#else
			system("clear");
	#endif
		}
};