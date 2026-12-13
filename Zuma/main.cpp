#include <iostream>
#include "Utility.h"
#include "Row.h"
#include "Game.h"
#include "ConsoleScreen.h"

int main()
{
	ConsoleScreen screen;
	Game game(&screen);
	game.Run();

	return 0;
}
