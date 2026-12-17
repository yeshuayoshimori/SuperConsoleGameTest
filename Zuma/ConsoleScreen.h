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
		

		//print the color in that index
		for (int i = 0; i < row.GetCount(); i++) {
			LOG("  ");
			DrawBall(row.GetColorAt(i));
		}
		LOG_LN("");
	}

	void ShowBallInHand(char color) override
	{
		currentBall = color;							//remember for drawing it again

		ClearScreen();									//every turn starts with a clean screen
		ShowTitle();									//the title stays at the top
		ShowInstructions();

		LOG_LN("============================================================");
		LOG_LN("");
		LOG_LN("");
		LOG("Ball in hand: ");
		DrawBall(color);
		LOG_LN("");
	}

	void ShowTitle() override
	{
		LOG_LN("=========================== Zuma ===========================");
	}

	void ShowInstructions() 
	{
		LOG_LN("Move the arrow with a and d and insert the ball with w");
		LOG_LN("Match three balls of the same color to delete them. Wipe out the entire row to win");
		LOG_LN("Green Ball "<< GREEN << 'O' << RESET << " - " << "Blue Ball " << BLUE << 'O' << RESET << " - " << "Red Ball " << RED << 'O' << RESET);
		LOG_LN("Rainbaw Ball: matches any ball color "<< MAGENTA << 'O' << RESET);
		LOG_LN("");

	}

	void ShowWin() override
	{
		endMessage = "You Won!";
	}

	void ShowLose() override
	{
		endMessage  = "Game Over";
	}

	bool AskMenu(std::string playText) override
	{
		int selected = 0;						//0 = play button, 1 = exit button
		while (true)
		{
			ClearScreen();
			ShowTitle();
			LOG_LN(endMessage);					//empty at start
			LOG_LN("");
			LOG("    ");
			DrawButton(playText, selected == 0);
			LOG("    ");
			DrawButton("Exit", selected == 1);
			LOG_LN("");
			LOG_LN("");

			LOG("a = left, d = right, w = choose: ");
			char key;
			if (!(std::cin >> key)) 
			{
				return false;
			}

			if (key == 'a' || key == 'A')
			{
				selected = 0;
			}
			else if (key == 'd' || key == 'D')
			{
				selected = 1;
			}
			else if (key == 'w' || key == 'W')
			{
				return selected == 0;
			}

		}
	}

	private: //Handling showing after enter the indexes and balls
		const Row* currentRow = nullptr;					//the last row shown
		char currentBall = '\0';							//the last ball to insert shown

		std::string endMessage = "";

		void ClearScreen()
		{
	#ifdef _WIN32
			system("cls");
	#else
			system("clear");
	#endif
		}

		//prints an O with the color of the ball, RESET goes back to the normal color
		void DrawBall(char color)
		{
			if (color == 'R')
			{
				LOG(RED << 'O' << RESET);
			}
			else if (color == 'G')
			{
				LOG(GREEN << 'O' << RESET);
			}
			else if (color == 'B')
			{
				LOG(BLUE << 'O' << RESET);
			}
			else if (color == 'W')
			{
				LOG(MAGENTA << 'O' << RESET);
			}
			else
			{
				LOG('O');
			}
		}

		//Draws the UI button
		void DrawButton(std::string text, bool selected)
		{
			if (selected) 
			{
				LOG(GREEN << " > [ " << text << " ] < " << RESET);
			}
			else 
			{
				LOG("  [ " << text << " ]  ");

			}
		}
};