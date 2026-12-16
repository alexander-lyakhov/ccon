#include <stdio.h>
#include <stdint.h>
#include <conio.h>
#include <unistd.h>
#include <string.h>
#include <windows.h>

#define CONSOLE_IMPLEMENTATION
#include "h/console.h"

// =============================================================================
// @@@ + App_render
// =============================================================================
void App_render(Console *console)
{
	Console_at(console, 0, 0);

	for (int y = 0; y < console->height; y++)
	{
		uint16_t g = 255 * y / console->height;

		for (int x = 0; x < console->width; x++)
		{
			uint16_t r = 255 - 255 * x / console->width;
			uint16_t b = 255 * x / console->width;
			RGB_BG(r, g, b);
			printf("%c", ' ');
		}
	}
}

// =============================================================================
// @@@ + App_listen
// =============================================================================
uint8_t App_listen(Console *console)
{
	if (Console_check_resize(console))
	{
		App_render(console);
	}

	if (_kbhit())
	{
		char key = _getch();
		if (key == 27) return 0;
	}
	return 1;
}

int main(int argc, const char *argv[])
{
	system("cls");

	if (argc > 1 && !strcmp(argv[1], "vt"))
		system("colortool/colortool.exe -q schemes/cmd-legacy.ini");

	Console console = Console_create();
	Console_mem_fill(&console, " ", 0x07);
	Console_set_cursor(&console, 0);
	Console_render(&console);

	App_render(&console);

	while (App_listen(&console))
	{
		usleep(50000);
	}

	RGB_RESET;

	Console_mem_free(&console);
	Console_set_cursor(&console, 1);

	return 0;
}