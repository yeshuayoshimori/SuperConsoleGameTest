#pragma once
#include <iostream>

#define LOG(X) std::cout << X
#define LOG_LN(X) LOG(X) << std::endl


//colors for the console
#define RESET   "\033[0m"
#define RED     "\033[91m"
#define GREEN   "\033[92m"
#define BLUE    "\033[96m"
#define MAGENTA "\033[95m"
