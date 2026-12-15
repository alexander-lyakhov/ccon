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
	Font *font;

} App;

// =============================================================================
// @@@ + App_free
// =============================================================================
void App_free(App *app)
{
	Console_mem_free(app->console);
	app->font = Font_free(app->font);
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

	for (int i = 0; i < app->font->view_height; i++)
		WriteConsoleOutputCharacter(
			console->handle,
			app->font->view_buff + i * app->font->view_width,
			app->font->view_width,
			(COORD){0, i},
			&console->written
		);
}

// =============================================================================
// @@@ + App_listen
// =============================================================================
uint8_t App_listen(App *app)
{
	if (_kbhit())
	{
		char key = _getch();
		if (key == 27) return 0;

		if (key < 32)
			return 1;


		if (key == 0 || key == 224)
		{
		    _getch();
			return 1;
		}

		if (Font_get_view_from_char(app->font, key))
			App_render_char(app);
	}
	return 1;
}

int main()
{
	system("cls");

	Console console = Console_create();
	Console_mem_fill(&console, " ", 0x07);

	CURSOR_HIDE;

	
	App app = {
		.console = &console,
		.font = Font_alloc(),
	};

	if (!Font_load(app.font, "DB_fnt.$C"))
		App_exit(&app, 1, "File open Error");

	Console_render(&console);

	while (App_listen(&app))
	{
		usleep(DELAY);
	}
	
	Console_at(&console, 10, 10);
	CURSOR_SAVE_POS;
	Console_at(&console, 20, 20);
	printf("1");
	CURSOR_RESTORE_POS;
	RGB_FG(0xff, 0xc0, 0);
	printf("2");
	SET_CURSOR_POS(40, 15);
	Console_textattr(&console, 0x3f);
	printf(" 3 ");
	// Console_textattr(&console, 0x07);
	RGBBG(40,40,40);
	RGBFG(0, 192, 224);

	gotoxy(&console, 30, 30);
	COORD pos = wherexy(&console);
	printf("x = %d, y = %d", pos.X, pos.Y);

	RGB_RESET;

	// App_free(&app);

	CURSOR_SHOW;

	return 0;
}