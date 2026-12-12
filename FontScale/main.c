#include <stdio.h>
#include <stdint.h>
#include <conio.h>
#include <windows.h>
#include <unistd.h>

#define FONT_IMPLEMENTATION
#include "h/font.h"

#define CONSOLE_IMPLEMENTATION
#include "h/console.h"

#define DELAY 50000

typedef struct {
	Console *console;
	char *font_buff;
	char *char_buff;
	char *view_buff;
} App;

// =============================================================================
// @@@ + App_free
// =============================================================================
void App_free(App *app)
{
	Console_mem_free(app->console);
	app->font_buff = Font_free();
}

// =============================================================================
// @@@ + App_exit
// =============================================================================
void App_exit(App *app, uint8_t exit_code, const char *message)
{
	if (exit_code)
		perror(message);

	App_free(app);

	exit(1);
}

// =============================================================================
// @@@ + App_render_char
// =============================================================================
void App_render_char(App *app)
{
	Console *console = app->console;

	/*
	for (int i = 0; i < CHAR_H; i++)
		WriteConsoleOutputCharacter(
			console->handle,
			app->char_buff + i * CHAR_W,
			CHAR_W,
			(COORD){0, i},
			&console->written
		);
	*/
	for (int i = 0; i < view_height; i++)
		WriteConsoleOutputCharacter(
			console->handle,
			app->view_buff + i * view_width,
			view_width,
			(COORD){0, i},
			&console->written
		);
}

// =============================================================================
// @@@ + App_listen
// =============================================================================
uint8_t App_listen(App *app)
{
	/*if (Console_check_resize(app->console))
		return App_resize(app);*/

	if (_kbhit())
	// if (1)
	{
		char key = _getch();
		if (key == 27) return 0;

		if (key == 0 || key == 224)
		{
		    _getch();
			return 1;
		}

		app->char_buff = Font_fill_char_buff(key);
		
		if (app->char_buff)
		{
		    app->view_buff = Font_scale();
		    // Font_print();
			App_render_char(app);
		}
	}
	return 1;
}

int main()
{
	system("cls");

	Console console = Console_create();
	Console_mem_fill(&console, " ", 0x07);

	App app = {
		.console = &console,
		.font_buff = Font_load("DB_fnt.$C"),
	};

	if (!app.font_buff)
		App_exit(&app, 1, "File open Error");

	Console_render(&console);

	while (App_listen(&app))
	{
		usleep(DELAY);
	}

	return 0;
}