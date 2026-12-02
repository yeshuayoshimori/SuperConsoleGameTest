#include <iostream>
#include "Utility.h"
#include "Row.h"
#include "Game.h"
#include "ConsoleScreen.h"

int main()
{
	ConsoleScreen screen;
	int position = screen.AskPosition(5);
	LOG_LN("You chose: " << position);

	return 0;

}
