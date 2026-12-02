#pragma once
#include "IScreen.h"
#include "Utility.h"

class ConsoleScreen : public IScreen
{
public:
	int AskPosition(int maxPosition) override
	{
		int position;
		do
		{
			LOG("Choose the number where you want to insert from 0 to " << maxPosition << ":");
			std::cin >> position;		//whatever was written gets saved in position

			if(std::cin.fail())			//is a c++ function, to check if the cin failed (for example, the player typed a letter)
			{
				std::cin.clear();		//removes the error state
				std::cin.ignore(1000, '\n');	//discards  whatever was written
				position = -1;			//set an invalid value so the condition of the while is true again and it runs again
			}

		} while (position < 0 || position > maxPosition);
		return position;
	}

	void ShowRow(const Row& row) override
	{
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
		LOG_LN("Color: " << color);
	}

	void ShowTitle() override
	{
		LOG_LN("=== Zuma ===");
		LOG_LN("To play press whatever button we do to start the game");
	}

	void ShowWin() override
	{
		LOG_LN("You Won!");
	}

	void ShowLose() override
	{
		LOG_LN("Game Over");
	}
};