#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <conio.h>
#include <windows.h>
#include <unistd.h>

#include "h/macros.h"
#include "h/defs.h"

#define FONT_IMPLEMENTATION
#include "h/font.h"

#define STATE_IMPLEMENTATION
#include "h/state.h"

#define VIEW_IMPLEMENTATION
#include "h/view.h"

#define CONSOLE_IMPLEMENTATION
#include "h/console.h"

typedef struct App {
	State   *state;
	View    *view;
	Console *console;
	void (*init)(struct App *app, const char *message);
	size_t (*get_scroll_width)(struct App*, size_t);

} App;

// =============================================================================
// @@@ + App_get_scroll_width_solid
// =============================================================================
size_t App_get_scroll_width_solid(App *app, size_t str_len)
{
	size_t scroll_width = str_len < SCROLL_CHAR_WIDTH ? str_len * CHAR_W: SCROLL_CHAR_WIDTH * CHAR_W;

	if (scroll_width > app->console->width)
		scroll_width = app->console->width;
	
	return scroll_width;
}

// =============================================================================
// @@@ + App_get_scroll_width_split
// =============================================================================
size_t App_get_scroll_width_split(App *app, size_t str_len)
{
	uint16_t cell_count   = str_len < SCROLL_CHAR_WIDTH ? str_len: SCROLL_CHAR_WIDTH;
	uint16_t scroll_width = cell_count * (CHAR_W + 1) - 1;
	
	app->view->cell_count = cell_count;

	if (scroll_width > app->console->width)
	{
		app->view->cell_count = (app->console->width + 1) / (CHAR_W + 1);
		scroll_width = app->view->cell_count * (CHAR_W + 1) - 1;
	}
	return scroll_width;
}

// =============================================================================
// @@@ + App_init
// =============================================================================
void App_init(App *app, const char *message)
{
	State *state = app->state;
	View *view = app->view;

	size_t scroll_width = app->get_scroll_width(app, strlen(message));

	if (!state->message)
		state->message = strdup(message);
	
	view->width             = scroll_width;
	view->tail              = 0;
	view->current_char      = &state->message[0];
	view->current_char_mask = BIT_MASK;
	view->current_char_view = char2view(message[0]);

	int screen_x            = (app->console->width - app->view->width) >> 1;
	int screen_y            = (app->console->height - CHAR_H) >> 1;

	//
	// Init view lines
	//
	for (int i = 0; i < CHAR_H; i++)
	{
		size_t start = app->console->width * (screen_y + i) + screen_x;

		view->buff_lines[i].start = app->console->buff + app->console->width * (screen_y + i) + screen_x;
		view->buff_lines[i].end   = view->buff_lines[i].start + scroll_width - 1;

		view->attr_lines[i].start = app->console->attrs + start;
		view->attr_lines[i].end   = view->attr_lines[i].start + scroll_width - 1;

		if (view->scroll == View_scroll_solid)
		{
			View_init_line_solid(
				view->buff_lines[i].start
			);
		}
		else
		{
			View_init_line_split(
				view->buff_lines[i].start
			);
		}
	}
}

// =============================================================================
// @@@ + App_destroy
// =============================================================================
void App_destroy(App *app)
{
	Console_mem_free(app->console);
	State_free(app->state);
}

// =============================================================================
// @@@ + App_resize
// =============================================================================
uint8_t App_resize(App *app)
{
	system("cls");

	Console_mem_reset(app->console);
	Console_mem_fill(app->console, " ", 0x07);

	app->init(app, app->state->message);

	Console_set_cursor(app->console, 0);

	return 1;
}

// =============================================================================
// @@@ + App_exit
// =============================================================================
void App_exit(App *app, uint8_t exit_code, const char *message)
{
	if (exit_code)
		perror(message);

	App_destroy(app);

	exit(1);
}

// =============================================================================
// @@@ + App_listen
// =============================================================================
uint8_t App_listen(App *app)
{
	if (Console_check_resize(app->console))
		return App_resize(app);

	if (_kbhit())
	// if (1)
	{
		char key = _getch();

		if (key == 27 || ((key | 32) == 'q'))
			return 0;
	}
	return 1;
}

// =============================================================================
// @@@ + App set flags
// =============================================================================
void App_set_split(App *app)
{
	app->get_scroll_width = App_get_scroll_width_split,
	app->view->scroll = View_scroll_split;
}

void App_set_text(App *app, const char *str)
{
	if (app->state->message)
		free(app->state->message);

	if (strlen(str))
		app->state->message = strdup(str);
}

// =============================================================================
// @@@ + App_check_args
// =============================================================================
uint8_t App_check_args(App *app, int argc, const char **argv)
{
	if (argc > 1)
	{
		for (int i = 1; i < argc; i++)
		{
			if (eq(argv[i], "-h") || eq(argv[i], "--help"))
			{
				printf("%-24s %-20s\n", "-h, --help", "Show help");
				printf("%-24s %-20s\n", "-s, --split", "Split indicator");
				printf("%-24s %-20s\n", "-t, --text [text]", "Define text to display");
				printf("%-24s %-20s\n", "-c, --color", "Different colors for background and text");
				printf("%-24s %-20s\n", "-r, --rgb", "RGB palette");
			
				return 0;
			}

			if (eq(argv[i], "-s") || eq(argv[i], "--split"))
			{
				App_set_split(app);
				continue;
			}

			if (eq(argv[i], "-t") || eq(argv[i], "--text"))
			{
				if (i < argc - 1) App_set_text(app, argv[i++ + 1]);
				continue;
			}

			if (eq(argv[i], "-c") || eq(argv[i], "--color"))
			{
				app->state->use_color = 1;
				continue;
			}

			if (eq(argv[i], "-r") || eq(argv[i], "--rgb"))
			{
				app->state->use_rgb = 1;
				continue;
			}

			fprintf(stderr, "Unknown flag: %s", argv[i]);

			return 0;
		}
	}
	return 1;
}

// =============================================================================
// @@@ + App_rgb
// =============================================================================
void App_rgb(App *app)
{
	Console *console = app->console;

	Console_at(console, 0, 0);

	for (int y = 0; y < console->height; y++)
	{
		uint16_t g = 255 * y / console->height;

		for (int x = 0; x < console->width; x++)
		{
			uint16_t r = 255 - 255 * x / console->width;
			uint16_t b = 255 * x / console->width;
			RGB_FG(r, g, b);
			printf("%c", ' ');
		}
	}
}

int main(int argc, const char *argv[])
{
	system("cls");

	Console console = Console_create();
	Console_mem_fill(&console, " ", 0x07);

	State state = {
		.font_buff = Font_load("DB_fnt.$C"),
		.message   = NULL,
		.use_color = 0,
		.use_rgb   = 0,
	};

	View view = {
		.state  = &state,
		.scroll = View_scroll_solid,
	};

	App app = {
		.state            = &state,
		.console          = &console,
		.view             = &view,
		.get_scroll_width = App_get_scroll_width_solid,
	};

	if (!state.font_buff)
		App_exit(&app, 1, "File open Error");

	if (!App_check_args(&app, argc, argv))
		App_exit(&app, 0, "");
	
	Console_set_cursor(&console, 0);

	App_init(&app, app.state->message
		? app.state->message
		: "Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.");
	
	if (state.use_rgb)
		App_rgb(&app);

	Console_render_buff(&console);
		
	while (App_listen(&app))
	{
		View_update(app.view);

		app.state->use_color == 1
			? Console_render(&console)
			: Console_render_buff(&console);

		usleep(DELAY);
	}
	
	Console_set_cursor(&console, 1);

	App_destroy(&app);

	if (state.use_rgb)
		RGB_RESET;
	
	return 0;
}
