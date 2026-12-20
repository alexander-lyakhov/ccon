#include <stdio.h>
#include <stdint.h>
#include <conio.h>
#include <windows.h>
#include <unistd.h>

#include "h/macros.h"

#define CONSOLE_IMPLEMENTATION
#include "h/console.h"

#define LIST_IMPLEMENTATION
#include "h/list.h"
/*
#define FRAME_LIST_IMPLEMENTATION
#include "h/frame-list.h"
*/
/*
#define LIST_DEFAULT_CAPACITY 16
#define LIST_WIDTH 32

// #define WCHAR wchar_t
typedef struct {
	uint32_t id;
	const WCHAR *name;

} ListItem;

typedef struct {
	Console *console;
	ListItem *items;
	WCHAR *line_buff;
	uint16_t size;
	uint16_t capacity;
	uint16_t width;
	uint16_t height;
	uint16_t _width;
	uint16_t _height;
	uint16_t attr;
	uint16_t selected_attr;
	uint16_t selected_index;
	uint16_t cursor_index;
	uint8_t  is_frame_enabled;
	COORD pos;

} List;

void List_select(List *list, uint16_t attr, int focus_index);

// =============================================================================
// @@@ + List_create
// =============================================================================
List List_create()
{
	List list = {
		.items            = malloc(sizeof(ListItem) * LIST_DEFAULT_CAPACITY),
		.line_buff        = malloc(LIST_WIDTH * sizeof(WCHAR)),
		.size             = 0,
		.capacity         = LIST_DEFAULT_CAPACITY,
		.width            = LIST_WIDTH,
		.height           = 12,
		.attr             = 0x3f,
		.selected_attr    = 0xF0,
		.selected_index   = 0,
		.cursor_index     = 0,
		.pos              = { 4, 4 },
		.is_frame_enabled = 0,
	};

	list._width  = list.is_frame_enabled ? list.width  - 2 : list.width;
	list._height = list.is_frame_enabled ? list.height - 2 : list.height;

	return list;
}

// =============================================================================
// @@@ + List_free
// =============================================================================
void List_free(List *list)
{
	if (list->items)
		free(list->items);

	if (list->line_buff)
		free(list->line_buff);

	list->items = NULL;
	list->line_buff = NULL;
}

// =============================================================================
// @@@ + List_add
// =============================================================================
void* List_add(List *list, ListItem *item)
{
	if (list->size == list->capacity)
	{
		list->capacity = list->capacity
			? list->capacity * 1.5
			: 16;
		
		list->items = realloc(
			list->items,
			list->capacity * sizeof(ListItem)
		);

		if (!list->items)
			return NULL;
	}

	list->items[list->size++] = *item;
	
	return list->items;
}

// =============================================================================
// @@@ + List_render
// =============================================================================
void List_render(List *list)
{
	if (list->_height > list->size)
		list->_height = list->size;

	for (uint16_t i = 0; i < list->_height; i++)
	{
		ListItem *item = list->items + i;

		memset(list->line_buff, ' ', list->_width);
		// memcpy( list->line_buff + 1, item->name, strlen(item->name) > list->_width - 2 ? list->_width - 2 : strlen(item->name) );
		swprintf(list->line_buff, LIST_WIDTH, L" %3d: %-*.*ls ", item->id, list->_width - 7, list->_width - 7, item->name);

		WriteConsoleOutputCharacterW(
			list->console->handle,
			list->line_buff,
			list->_width,
			(COORD){list->pos.X, list->pos.Y + i},
			&list->console->written
		);

		FillConsoleOutputAttribute(
			list->console->handle,
			list->attr,
			list->_width,
			(COORD){list->pos.X, list->pos.Y + i},
			&list->console->written
		);
	}

	List_select(
		list,
		list->selected_attr,
		list->selected_index
	);
}

// =============================================================================
// @@@ + List_scroll
// =============================================================================
void List_scroll(List *list, int offset_index)
{
	for (uint16_t i = 0; i < list->_height; i++)
	{
		ListItem *item = list->items + offset_index + i;

		memset(list->line_buff, ' ', list->_width);
		swprintf(list->line_buff, LIST_WIDTH, L" %3d: %-*.*ls ", item->id, list->_width - 7, list->_width - 7, item->name);

		WriteConsoleOutputCharacterW(
			list->console->handle,
			list->line_buff,
			list->_width,
			(COORD){list->pos.X, list->pos.Y + i},
			&list->console->written
		);
	}
}

// =============================================================================
// @@@ + List_select
// =============================================================================
void List_select(List *list, uint16_t attr, int selected_index)
{
	FillConsoleOutputAttribute(
		list->console->handle,
		attr,
		list->_width,
		(COORD){list->pos.X, list->pos.Y + selected_index},
		&list->console->written
	);
}

// =============================================================================
// @@@ + List_move_next
// =============================================================================
void List_move_next(List *list)
{
	if (list->selected_index < list->_height - 1)
	{
		List_select(
			list,
			list->attr,
			list->selected_index++
		);
		
		List_select(
			list,
			list->selected_attr,
			list->selected_index
		);
	}

	if (list->cursor_index < list->size - 1)
		list->cursor_index++;

	if (list->selected_index < list->cursor_index)
		List_scroll(list, list->cursor_index - list->selected_index);
}

// =============================================================================
// @@@ + List_move_prev
// =============================================================================
void List_move_prev(List *list)
{
	if (list->selected_index > 0)
	{
		List_select(
			list,
			list->attr,
			list->selected_index--
		);
		
		List_select(
			list,
			list->selected_attr,
			list->selected_index
		);
	}

	if (list->cursor_index > 0)
	{
		list->cursor_index--;

		if (list->selected_index == 0)
			List_scroll(list, list->cursor_index - list->selected_index);
	}
}

// =============================================================================
// @@@ + List_listen
// =============================================================================
uint8_t List_listen(List *list)
{
	for(;;)
	{
		int key = _getch();

		if (key == KEY_ESCAPE || ((key | 32) == 'q'))
			return 0;

		if (key == 0 || key == 224)
		{
			key = _getch();

			if (key == KEY_UP)
				List_move_prev(list);

			if (key == KEY_DOWN)
				List_move_next(list);
		}
	}
	return 1;
}
*/
int main()
{
	system("cls");

	Console console = Console_create();
	// Console_mem_fill(&console, " ", 0x07);
	// Console_render(&console);
	Console_set_cursor(&console, 0);

	ListItem items[] = {
		{1, L"Far Cry"},
		{2, L"Firewatch"},
		{3, L"Grand Theft Auto - San Andreas"},
		{4, L"minecraft-1.17.1.fabric.optifine.voxel.rei.wthit"},
		{5, L"Mirrors Edge"},
		{6, L"Mirrors Edge - Catalyst"},
		{7, L"over the hill"},
		{8, L"Portal 2"},
		{9, L"Quake Enhanced"},
		{10, L"Shadow Tactics - Blades of the Shogun"},
		{11, L"Shadow Tactics Blades of the Shogun - Aiko's Choice"},
		{12, L"Stray"},
		{13, L"Submerged"},
		{14, L"The Witness"},
		{15, L"Vector"},
		{16, L"Far Cry"},
		{17, L"Firewatch"},
		{18, L"Grand Theft Auto - San Andreas"},
		{19, L"minecraft-1.17.1.fabric.optifine.voxel.rei.wthit"},
		{20, L"Mirrors Edge"},
		{21, L"Mirrors Edge - Catalyst"},
		{22, L"over the hill"},
		{23, L"Portal 2"},
		{24, L"Quake Enhanced"},
		{25, L"Shadow Tactics - Blades of the Shogun"},
		{26, L"Shadow Tactics Blades of the Shogun - Aiko's Choice"},
		{27, L"Stray"},
		{28, L"Submerged"},
		{29, L"The Witness"},
		{30, L"Vector"},
		{31, L"Вектор"},
	};

	List list = List_create();
	list.base.console = &console;
	// list.console = &console;
	/*
	List list = {
		.console        = &console,
		.items          = malloc(sizeof(ListItem) * LIST_DEFAULT_CAPACITY),
		.line_buff           = malloc(LIST_WIDTH),
		.size           = 0,
		.capacity       = LIST_DEFAULT_CAPACITY,
		.width          = LIST_WIDTH,
		.height         = 12,
		.attr           = 0x3f,
		.selected_attr  = 0xF0,
		.selected_index = 0,
		.cursor_index   = 0,
		.pos            = { 4, 4 },
	};
	*/
	for (int i = 0; i < sizeof(items) / sizeof(*items); i++)
	{
		// List_add(&list, items[i].id, (WCHAR*)items[i].name);
		list.add(&list.base, items[i].id, (WCHAR*)items[i].name);
	}

	// List_add(&list, &(ListItem){16, "Unreal Tournament 2004"});

	List_render(&list);
	List_listen(&list);
	List_free(&list);
	Console_mem_free(&console);
	Console_set_cursor(&console, 1);

	return 0;
}