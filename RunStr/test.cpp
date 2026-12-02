#include <iostream>
#include <conio.h>

#define CONSOLE_IMPLEMENTATION
#include "h/console.h"

using namespace std;

int main(int argc, const char *argv[])
{
	SetConsoleOutputCP(65001);

	Console console = Console_create();
	Console_mem_fill(&console, "%", 0x03);
	Console_render(&console);

	_getch();

	return 0;
}
