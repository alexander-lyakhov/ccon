#ifndef CONSOLE_H__
#define CONSOLE_H__

#include <stdint.h>
#include <windows.h>
#include <assert.h>

typedef wchar_t WCHR;

#ifdef __cplusplus
extern "C" {
#endif

typedef struct _Console {
	HANDLE handle;
	CONSOLE_SCREEN_BUFFER_INFO csbi;
	CONSOLE_CURSOR_INFO cursor_info;
	CONSOLE_FONT_INFO cfi;
	DWORD written;

	void* buff;
	WORD* attrs;

	uint16_t width;
	uint16_t height;
	uint16_t size;

	short font_width;
	short font_height;
	float font_ar;

	void (*mem_alloc)(struct _Console *console);
	void (*mem_fill) (struct _Console *console, const void *fillchar, WORD attr);

} Console;

// public API
//-------------------------------------------------------------------------------
Console Console_create();
Console Console_createW();
void    Console_mem_alloc    (Console *console);
void    Console_mem_fill     (Console *console, const void *fillchar, WORD attr);
void    Console_mem_free     (Console *console);
void    Console_mem_reset    (Console *console);
void    Console_set_cursor   (Console *console, uint8_t value);
void    Console_at           (Console *console, SHORT x, SHORT y);
COORD   Console_wherexy      (Console *console);
void    Console_textattr     (Console *console, short attr);
uint8_t Console_check_resize (Console *console);
void    Console_render       (Console *console);
void    Console_render_buff  (Console *console);
void    Console_render_buffW (Console *console);
void    Console_render_attrs (Console *console);
//-------------------------------------------------------------------------------
// end of public API

#ifdef __cplusplus
}
#endif

#endif // end of CONSOLE_H__

/*******************************************************************************
#####                      #####################################################
#####    IMPLEMENTATION    #####################################################
#####                      #####################################################
*******************************************************************************/

// #define CONSOLE_IMPLEMENTATION
#ifdef CONSOLE_IMPLEMENTATION

#define wherexy Console_wherexy
#define gotoxy  Console_at

//      Sequence alias        Code
//      -------------------- ----------------
#define SAVE_CURSOR_POS      CURSOR_SAVE_POS
#define RESTORE_CURSOR_POS   CURSOR_RESTORE_POS
#define HIDE_CURSOR          CURSOR_HIDE
#define SHOW_CURSOR          CURSOR_SHOW
#define SET_CURSOR_POS       CURSOR_SET_POS
#define RGBFG                RGB_FG
#define RGBBG                RGB_BG

#define CURSOR_SAVE_POS      printf("\033[s")
#define CURSOR_RESTORE_POS   printf("\033[u")
#define CURSOR_SET_POS(x, y) printf("\033[%d;%dH", (y), (x))
#define CURSOR_HIDE          printf("\033[?25l")
#define CURSOR_SHOW          printf("\033[?25h")

#define CLEAR_SCREEN_DOWN    printf("\033[0J") // erase from cursor until end of screen
#define CLEAR_SCREEN_UP      printf("\033[1J") // erase from cursor to beginning of screen
#define CLEAR_SCREEN         printf("\033[2J") // erase entire screen

#define CLEAR_EOL            printf("\033[0K") // erase from cursor to end of line
#define CLEAR_BOL            printf("\033[1K") // erase start of line to the cursor
#define CLEAR_LINE           printf("\033[2K") // erase the entire line

#define RGB_FG(r, g, b)      printf("\033[38;2;%d;%d;%dm", (r), (g), (b))
#define RGB_BG(r, g, b)      printf("\033[48;2;%d;%d;%dm", (r), (g), (b))
#define RGB_RESET            printf("\033[0m")

static void _Console_mem_alloc (Console *console);
static void _Console_mem_allocW(Console *console);

static void _Console_mem_fill (Console *console, const void *fillchar, WORD attr);
static void _Console_mem_fillW(Console *console, const void *fillchar, WORD attr);

typedef enum {
	CURSOR_IS_HIDDEN,
	CURSOR_IS_VISIBLE

} ConsoleCursorVisibility;

static Console _Console_create()
{
	HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);

	CONSOLE_SCREEN_BUFFER_INFO csbi;
	CONSOLE_CURSOR_INFO cursor_info;
	CONSOLE_FONT_INFO cfi;

	GetConsoleScreenBufferInfo(
		handle, &csbi
	);
	GetConsoleCursorInfo(
		handle, &cursor_info
	);
	GetCurrentConsoleFont(
		handle, 1, &cfi
	);
	COORD FONT = GetConsoleFontSize(
		handle, cfi.nFont
	);

	uint16_t width  = csbi.srWindow.Right + 1;
	uint16_t height = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
	uint16_t size   = width * height;

	return (Console) {
		.handle      = handle,
		.csbi        = csbi,
		.cursor_info = cursor_info,
		.cfi         = cfi,
		.width       = width,
		.height      = height,
		.size        = size,
		.font_width  = FONT.X,
		.font_height = FONT.Y,
		.font_ar     = (float)FONT.X / FONT.Y,
	};
}

// =============================================================================
// @@@ + Console_create
// =============================================================================
Console Console_create()
{
	Console console = _Console_create();

	console.mem_alloc = _Console_mem_alloc;
	console.mem_fill  = _Console_mem_fill;

	// console.mem_alloc(&console);
	
	return console;
}

// =============================================================================
// @@@ + Console_createW
// =============================================================================
Console Console_createW()
{
	Console console = _Console_create();

	console.mem_alloc = _Console_mem_allocW;
	console.mem_fill  = _Console_mem_fillW;

	console.mem_alloc(&console);
	
	return console;
}

// =============================================================================
// @@@ + Console_mem_alloc
// =============================================================================
void Console_mem_alloc(Console *console)
{
	if (console->buff)  return;
	if (console->attrs) return;
	
	console->mem_alloc(console);
}

static void _Console_mem_alloc(Console *console)
{
	console->buff  = malloc(console->size * sizeof(char));
	console->attrs = (WORD*)malloc(console->size * sizeof(WORD));
}

static void _Console_mem_allocW(Console *console)
{
	console->buff  = (void*)malloc(console->size * sizeof(WCHR));
	console->attrs = (WORD*)malloc(console->size * sizeof(WORD));
}

// =============================================================================
// @@@ + Console_mem_fill
// =============================================================================
void Console_mem_fill(Console *console, const void *fillchar, WORD attr)
{
	if (console->buff == NULL)
		console->mem_alloc(console);

	console->mem_fill(console, fillchar, attr);
}

static void _Console_mem_fill(Console *console, const void *fillchar, WORD attr)
{
	char *b = (char*)console->buff;
	WORD *a = (WORD*)console->attrs;

	for (size_t i = 0; i < console->size; i++)
	{
		*b++ = *(char*)fillchar;
		*a++ = attr;
	}
}

static void _Console_mem_fillW(Console *console, const void *fillchar, WORD attr)
{
	WCHR *b = (WCHR*)console->buff;
	WORD *a = (WORD*)console->attrs;

	for (size_t i = 0; i < console->size; i++)
	{
		*b++ = *(WCHR*)fillchar;
		*a++ = attr;
	}
}

// =============================================================================
// @@@ + Console_mem_free
// =============================================================================
void Console_mem_free(Console *console)
{
	if (console->buff)
		free(console->buff);

	if (console->attrs)
		free(console->attrs);

	console->buff  = NULL;
	console->attrs = NULL;
}

// =============================================================================
// @@@ + Console_mem_reset
// =============================================================================
void Console_mem_reset(Console *console)
{
	Console_mem_free(console);
	Console_mem_alloc(console);
}

// =============================================================================
// @@@ + Console_set_cursor
// =============================================================================
void Console_set_cursor(Console *console, uint8_t value)
{
	console->cursor_info.bVisible = value;
	
	SetConsoleCursorInfo(
		console->handle,
		&console->cursor_info
	);
}

// =============================================================================
// @@@ + Console_at ( gotoxy )
// =============================================================================
void Console_at(Console *console, SHORT x, SHORT y)
{
	SetConsoleCursorPosition(console->handle, (COORD){x, y});
}

// =============================================================================
// @@@ + Console_wherexy
// =============================================================================
COORD Console_wherexy(Console *console)
{
	GetConsoleScreenBufferInfo(console->handle, &console->csbi);

	return (COORD){
		console->csbi.dwCursorPosition.X,
		console->csbi.dwCursorPosition.Y,
	};
}

// =============================================================================
// @@@ + Console_textattr
// =============================================================================
void Console_textattr(Console *console, short attr)
{
	SetConsoleTextAttribute(console->handle, attr);
}

// =============================================================================
// @@@ + Console_check_resize
// =============================================================================
uint8_t Console_check_resize(Console *console)
{
	GetConsoleScreenBufferInfo(
		console->handle, &(console->csbi)
	);
	GetCurrentConsoleFont(
		console->handle, 1, &(console->cfi)
	);
	COORD FONT = GetConsoleFontSize(
		console->handle, console->cfi.nFont
	);

	uint16_t width  = console->csbi.srWindow.Right  + 1;
	uint16_t height = console->csbi.srWindow.Bottom - console->csbi.srWindow.Top + 1;

	if (console->width != width || console->height != height || console->font_height != FONT.Y)
	{
		console->width       = width;
		console->height      = height;
		console->size        = width * height;
		console->font_width  = FONT.X;
		console->font_height = FONT.Y;
		console->font_ar     = (float)FONT.X / FONT.Y;

		return 1; // Console size has been changed
	}

	return 0; // Console size stays the same
}

// =============================================================================
// @@@ + Console_render
// =============================================================================
void Console_render(Console *console)
{
	Console_render_buff(console);
	Console_render_attrs(console);
}

// =============================================================================
// @@@ + Console_render_buff
// =============================================================================
void Console_render_buff(Console *console)
{
	assert(console->buff != NULL && ">>> console->buff is NULL <<<");

	WriteConsoleOutputCharacter(
		console->handle,
		(char*)console->buff,
		console->size,
		(COORD){0, 0},
		&console->written
	);
}

// =============================================================================
// @@@ + Console_render_buffW
// =============================================================================
void Console_render_buffW(Console *console)
{
	assert(console->buff != NULL && ">>> console->buff is NULL <<<");

	WriteConsoleOutputCharacterW(
		console->handle,
		(WCHR*)console->buff,
		console->size,
		(COORD){0, 0},
		&console->written
	);
}

// =============================================================================
// @@@ + Console_render_attrs
// =============================================================================
void Console_render_attrs(Console *console)
{
	assert(console->attrs != NULL && ">>> console->attrs is NULL <<<");

	WriteConsoleOutputAttribute(
		console->handle,
		console->attrs,
		console->size,
		(COORD){0, 0},
		&console->written
	);
}

#endif
