#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <conio.h>
#include <windows.h>
#include <unistd.h>

#include "h/macros.h"

#define SEEK_OFFSET 17
#define DEFAULT_FB_SIZE 768
#define TARGET_FB_SIZE 3072
#define DEFAULT_CHAR_W 8
#define DEFAULT_CHAR_H 8
#define CHAR_W 16
#define CHAR_H 16
#define SCROLL_CHAR_WIDTH 8

#define BIT_MASK 0b1000000000000000
#define ON_BIT '#'
#define NO_BIT '.'
#define ON_BIT_ATTR 0x07
#define NO_BIT_ATTR 0x08
#define DELAY 33300

#define char2view(ascii) (uint16_t*)state->font_buff + ((ascii) - 32) * CHAR_H
#define eq(a, b) !strcmp((a), (b))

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

} App;

// =============================================================================
// @@@ + App_load_font
// =============================================================================
uint8_t App_load_font(App *app, const char *filename)
{
	State *state = app->state;
	FILE *fp = fopen(filename, "rb");

	if (!fp) return 0;

	fseek(fp, SEEK_OFFSET, SEEK_SET); // seek 17 bytes forward

	state->font_buff = malloc(TARGET_FB_SIZE);

	char byte = 0;

	for(uint16_t *p = (uint16_t*)state->font_buff; ; p += 2)
	{
		int byte = fgetc(fp);

		if (byte == EOF) break;

		*p = 0;

		for (int i = 0; i < DEFAULT_CHAR_W; i++)
		{
			char bit = (byte & 128) ? 1 : 0;

			*p <<= 1;
			*p |= bit;

			*p <<= 1;
			*p |= bit;
			
			byte <<= 1;
		}
		
		*(p + 1) = *p;
	}

	fclose(fp);

	return 1;
}


// =============================================================================
// @@@ + App_init_solid
// =============================================================================
void App_init_solid(App *app, const char *message)
{
	State *state = app->state;
	View *view = app->view;

	size_t str_len      = strlen(message);
	size_t scroll_width = str_len < SCROLL_CHAR_WIDTH ? str_len * CHAR_W: SCROLL_CHAR_WIDTH * CHAR_W;

	if (scroll_width > app->console->width)
		scroll_width = app->console->width;

	if (!state->message)
		state->message = strdup(message);
	
	view->width             = scroll_width;
	view->tail              = 0;
	view->current_char      = &state->message[0];
	view->current_char_mask = BIT_MASK;
	view->current_char_view = char2view(message[0]);

	int screen_x                 = (app->console->width - app->view->width) >> 1;
	int screen_y                 = (app->console->height - CHAR_H) >> 1;

	//
	// Init view lines
	//
	for (int i = 0; i < CHAR_H; i++)
	{
		size_t start = app->console->width * (screen_y + i) + screen_x;

		view->buff_lines[i].start = app->console->buff + start;
		view->buff_lines[i].end   = view->buff_lines[i].start + scroll_width - 1;

		view->attr_lines[i].start = app->console->attrs + start;
		view->attr_lines[i].end   = view->attr_lines[i].start + scroll_width - 1;

		memset(view->buff_lines[i].start, NO_BIT, scroll_width);
	}
}

// =============================================================================
// @@@ + App_init_split
// =============================================================================
void App_init_split(App *app, const char *message)
{
	State *state = app->state;
	View *view = app->view;

	uint16_t str_len      = strlen(message);
	uint16_t cell_count   = str_len < SCROLL_CHAR_WIDTH ? str_len: SCROLL_CHAR_WIDTH;
	uint16_t scroll_width = cell_count * (CHAR_W + 1) - 1;
	
	view->cell_count = cell_count;

	if (scroll_width > app->console->width)
	{
		view->cell_count = (app->console->width + 1) / (CHAR_W + 1);
		scroll_width     = view->cell_count * (CHAR_W + 1) - 1;
	}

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

		for (int char_index = 0; char_index < view->cell_count; char_index++)
		{
			memset(
				view->buff_lines[i].start + char_index * CHAR_W + char_index,
				NO_BIT,
				CHAR_W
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

	CURSOR_INIT(app);
	CURSOR_HIDE(app);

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
	app->init = App_init_split;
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

			fprintf(stderr, "Unknown flag: %s", argv[i]);

			return 0;
		}
	}
	return 1;
}

int main(int argc, const char *argv[])
{
	system("cls");

	Console console = Console_create();
	Console_mem_fill(&console, " ", 0x07);

	State state = { 0 };

	View view   = { 0 };
	view.state  = &state;
	view.scroll = View_scroll_solid;

	App app = {
		.state     = &state,
		.console   = &console,
		.view      = &view,
		.init      = App_init_solid,
	};

	if (!App_check_args(&app, argc, argv))
		App_exit(&app, 0, "");

	if (!App_load_font(&app, "DB_fnt.$C"))
		App_exit(&app, 1, "File open Error");
	
	CURSOR_INIT(&app);
	CURSOR_HIDE(&app);

	app.init(&app, app.state->message
		? app.state->message
		: "Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.");
	
	Console_render(&console);
		
	while (App_listen(&app))
	{
		View_update(app.view);

		app.state->use_color
			? Console_render(&console)
			: Console_render_buff(&console);

		usleep(DELAY);
	}
	
	CURSOR_SHOW(&app);	

	App_destroy(&app);
	
	return 0;
}
