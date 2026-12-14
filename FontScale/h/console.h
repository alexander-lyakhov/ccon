#ifndef CONSOLE_H__
#define CONSOLE_H__

typedef wchar_t WCHR;

#ifdef __cplusplus
extern "C" {
#endif

#define gotoxy(__console_ptr, __x, __y) Console_at((__console_ptr), __x, __y);
#define  setxy(__console_ptr, __x, __y) Console_at((__console_ptr), __x, __y);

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

// #define CONSOLE_IMPLEMENTATION
#ifdef CONSOLE_IMPLEMENTATION

#include <stdint.h>
#include <windows.h>

#define CURSOR_SHOW(__console_ptr) Console_set_cursor((__console_ptr), 1)
#define CURSOR_HIDE(__console_ptr) Console_set_cursor((__console_ptr), 0)

static void _Console_mem_alloc (Console *console);
static void _Console_mem_allocW(Console *console);

static void _Console_mem_fill (Console *console, const void *fillchar, WORD attr);
static void _Console_mem_fillW(Console *console, const void *fillchar, WORD attr);

typedef enum {
	CURSOR_IS_HIDDEN,
	CURSOR_IS_VISIBLE

} ConsoleCursorVisibility;

static Console* _Console_create()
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

	Console *console     = (Console*)malloc(sizeof(Console));
	console->handle      = handle;
	console->csbi        = csbi;
	console->cursor_info = cursor_info;
	console->cfi         = cfi;
	console->width       = width;
	console->height      = height;
	console->size        = size;
	console->font_width  = FONT.X;
	console->font_height = FONT.Y;
	console->font_ar     = (float)FONT.X / FONT.Y;

	return console;
}

// =============================================================================
// @@@ + Console_create
// =============================================================================
Console Console_create()
{
	Console *console = _Console_create();

	console->mem_alloc = _Console_mem_alloc;
	console->mem_fill  = _Console_mem_fill;

	console->mem_alloc(console);
	
	return *console;
}

// =============================================================================
// @@@ + Console_createW
// =============================================================================
Console Console_createW()
{
	Console *console = _Console_create();

	console->mem_alloc = _Console_mem_allocW;
	console->mem_fill  = _Console_mem_fillW;

	console->mem_alloc(console);
	
	return *console;
}

// =============================================================================
// @@@ + Console_mem_alloc
// =============================================================================
void Console_mem_alloc(Console *console) {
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
void Console_mem_fill(Console *console, const void *fillchar, WORD attr) {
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
// @@@ + Console_at
// =============================================================================
void Console_at(Console *console, SHORT x, SHORT y)
{
	SetConsoleCursorPosition(console->handle, (COORD){x, y});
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
	WriteConsoleOutputAttribute(
		console->handle,
		console->attrs,
		console->size,
		(COORD){0, 0},
		&console->written
	);
}

#endif
