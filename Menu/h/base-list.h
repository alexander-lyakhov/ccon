#ifndef BaseList_H__
#define BaseList_H__

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include <stddef.h>
#include <windows.h>

#include "console.h"

#ifndef TEXT_CHAR
	#define TEXT_CHAR char
#endif

#define LIST_DEFAULT_CAPACITY 16
#define LINE_BUFF_SIZE 256

typedef struct {
	uint32_t id;
	void *name;

} ListItem;

typedef struct BaseList {
	Console   *console;
	void  *items;
	TEXT_CHAR *line_buff;
	uint16_t size;
	uint16_t capacity;
	uint16_t width;
	uint16_t height;
	uint16_t attr;
	uint16_t selected_attr;
	uint16_t selected_index;
	uint16_t cursor_index;
	uint16_t item_size;
	COORD pos;
	void (*onscroll)(void*, int);
	void (*render_item)(struct BaseList *list, void *item);

} BaseList;

typedef void (*RenderItem)(struct BaseList *list, void *item);

// public API
//----------------------------------------------------------------------------------
      BaseList* BaseList_create_ref  (Console *console, RenderItem);
      BaseList  BaseList_create      (Console *console, RenderItem);
      void      BaseList_free        (void *lst);
      void*     BaseList_add_item    (void *lst, void *item, size_t item_size);
      void      BaseList_render_item (BaseList *list, void *item);
      void      BaseList_render      (void *lst);
      void      BaseList_scroll      (void *lst, int offset_index);
      void      BaseList_select      (void *lst, uint16_t attr, short selected_index);
      void      BaseList_move_next   (void *lst);
      void      BaseList_move_prev   (void *lst);
const void*     BaseList_listen      (void *lst);

#define BaseList_add(__list, __item)               BaseList_add_item((__list), (__item), sizeof(*(__item)))
#define BaseList_set_width(__list, __width)        (__list)->width = (__width) < 4 ? 4 : __width
#define BaseList_set_height(__list, __height)      (__list)->height = (__height) < 2 ? 2 : __height
#define BaseList_set_attr(__list, __attr)          (__list)->attr = (__attr)
#define BaseList_set_selected_attr(__list, __attr) (__list)->selected_attr = (__attr)
#define BaseList_set_pos(__list, __x, __y)         (__list)->pos = (COORD){(__x), (__y)}
#define BaseList_set_render_item(__list, __fn)     (__list)->render_item = (__fn)
#define BaseList_is_empty(__list)                  (__list)->size == 0

#define RENDER_ITEM_W(__list, __format, ...)       swprintf((__list)->line_buff, LINE_BUFF_SIZE, (__format), __VA_ARGS__)
#define RENDER_ITEM(__list, __format, ...)          sprintf((__list)->line_buff, (__format), __VA_ARGS__)
//----------------------------------------------------------------------------------
// End of public API

#endif

/*******************************************************************************
#####                      #####################################################
#####    IMPLEMENTATION    #####################################################
#####                      #####################################################
*******************************************************************************/

// #define BASE_LIST_IMPLEMENTATION
#ifdef BASE_LIST_IMPLEMENTATION

#include "macros.h"

// =============================================================================
// @@@ + BaseList_create_ref
// =============================================================================
BaseList* BaseList_create_ref(Console *console, RenderItem render_item_callback)
{
	static BaseList list = { 0 };

	static TEXT_CHAR line_buff[LINE_BUFF_SIZE];
	
	list.console        = console;
	list.items          = NULL; // malloc(sizeof(ListItem) * LIST_DEFAULT_CAPACITY);
	list.line_buff      = line_buff;
	list.size           = 0;
	list.capacity       = LIST_DEFAULT_CAPACITY;
	list.item_size      = 0;
	list.width          = 32;
	list.height         = 12;
	list.attr           = 0x07;
	list.selected_attr  = 0x70;
	list.selected_index = 0;
	list.cursor_index   = 0;
	list.pos            = (COORD){ 0, 0 };
	list.onscroll       = NULL;
	list.render_item    = render_item_callback ? render_item_callback : BaseList_render_item;

	return &list;
}

// =============================================================================
// @@@ + BaseList_create
// =============================================================================
BaseList BaseList_create(Console *console, RenderItem render_item_callback)
{
	return *BaseList_create_ref(console, render_item_callback);
}

// =============================================================================
// @@@ + BaseList_free
// =============================================================================
void BaseList_free(void *lst)
{
	BaseList *list = (BaseList*)lst;

	if (list->items)
		free(list->items);

	list->items = NULL;
}

// =============================================================================
// @@@ + BaseList_add_item
// =============================================================================
void* BaseList_add_item(void *lst, void *item, size_t item_size)
{
	BaseList *list = (BaseList*)lst;

	if (list->item_size == 0)
		list->item_size = item_size;

	if (list->items == NULL)
		list->items = malloc(list->item_size * LIST_DEFAULT_CAPACITY);

	if (list->size == list->capacity)
	{
		list->capacity = list->capacity
			? list->capacity * 1.5
			: 16;
			
		list->items = realloc(
			list->items,
			list->capacity * list->item_size
		);

		if (!list->items)
			return NULL;
	}

	// list->items[list->size++] = *(ListItem*)item;
	memcpy(
		(char*)list->items + list->item_size * list->size++,
		item,
		list->item_size
	);
	
	return list->items;
}

// =============================================================================
// @@@ + BaseList_render_item
// =============================================================================
void BaseList_render_item(BaseList *list, void *item)
{
	/*
	RENDER_ITEM_W(list, L" %2d: %-*.*ls ",
		item->id,
		list->width - 7,
		list->width - 7,
		item->name
	);
	*/
	/*RENDER_ITEM(list, " %2d: %-*.*s ",
		item->id,
		list->width - 7,
		list->width - 7,
		item->name
	);
	*/
	RENDER_ITEM(list, " 0x%p ", item);
	// 7 потому, что 1 пробел слева + 3 символа для числа + 1 символ ":" + 1 пробел после двоеточия + 1 пробел справа
}

// =============================================================================
// @@@ + BaseList_render
// =============================================================================
void BaseList_render(void *lst)
{
    BaseList *list = (BaseList*)lst;

	if (list->height > list->size)
		list->height = list->size;

	for (short i = 0; i < list->height; i++)
	{
		// ListItem *item = (ListItem*)list->items + i;
		void *item = (char*)list->items + i * list->item_size;

		// memset(list->line_buff, L' ', list->width);
		/*memcpy(
			list->line_buff + 1,
			item->name,
			strlen(item->name) > list->width - 2
				? list->width - 2
				: strlen(item->name)
		);*/
		list->render_item(list, item);

		WriteConsoleOutputCharacter(
			list->console->handle,
			list->line_buff,
			list->width,
			(COORD){list->pos.X, (short)(list->pos.Y + i)},
			&list->console->written
		);

		FillConsoleOutputAttribute(
			list->console->handle,
			list->attr,
			list->width,
			(COORD){list->pos.X, (short)(list->pos.Y + i)},
			&list->console->written
		);
	}

	BaseList_select(
		list,
		list->selected_attr,
		list->selected_index
	);
}

// =============================================================================
// @@@ + BaseList_scroll
// =============================================================================
void BaseList_scroll(void *lst, int offset_index)
{
	BaseList *list = (BaseList*)lst;

	for (short i = 0; i < list->height; i++)
	{
		void *item = (char*)list->items + (offset_index + i) * list->item_size;

		list->render_item(list, item);

		WriteConsoleOutputCharacter(
			list->console->handle,
			list->line_buff,
			list->width,
			(COORD){list->pos.X, (short)(list->pos.Y + i)},
			&list->console->written
		);
	}
}

// =============================================================================
// @@@ + BaseList_select
// =============================================================================
void BaseList_select(void *lst, uint16_t attr, short selected_index)
{
	BaseList *list = (BaseList*)lst;
		
	FillConsoleOutputAttribute(
		list->console->handle,
		attr,
		list->width,
		(COORD){list->pos.X, (short)(list->pos.Y + selected_index)},
		&list->console->written
	);
}

// =============================================================================
// @@@ + BaseList_move_next
// =============================================================================
void BaseList_move_next(void *lst)
{
	BaseList *list = (BaseList*)lst;

	if (list->selected_index < list->height - 1)
	{
		BaseList_select(
			list,
			list->attr,
			list->selected_index++
		);
		
		BaseList_select(
			list,
			list->selected_attr,
			list->selected_index
		);
	}

	if (list->cursor_index < list->size - 1)
		list->cursor_index++;

	if (list->selected_index < list->cursor_index)
		BaseList_scroll(list, list->cursor_index - list->selected_index);

	if (list->onscroll)
		list->onscroll(list, list->cursor_index * list->height / list->size);
}

// =============================================================================
// @@@ + BaseList_move_prev
// =============================================================================
void BaseList_move_prev(void *lst)
{
	BaseList *list = (BaseList*)lst;

	if (list->selected_index > 0)
	{
		BaseList_select(
			list,
			list->attr,
			list->selected_index--
		);
		
		BaseList_select(
			list,
			list->selected_attr,
			list->selected_index
		);
	}

	if (list->cursor_index > 0)
	{
		list->cursor_index--;

		if (list->selected_index == 0)
			BaseList_scroll(list, list->cursor_index - list->selected_index);
	}

	if (list->onscroll)
		list->onscroll(list, list->cursor_index * list->height / list->size);
}

// =============================================================================
// @@@ + BaseList_listen
// =============================================================================
const void* BaseList_listen(void *lst)
{
    BaseList *list = (BaseList*)lst;

	for(;;)
	{
		int key = _getch();

		if (key == KEY_ESCAPE || ((key | 32) == 'q'))
			return NULL;

		if (key == 13)
			return (char*)list->items + list->cursor_index * list->item_size; // char* used because type must be 1 byte length

		if (key == 0 || key == 224)
		{
			key = _getch();

			if (key == KEY_UP)
				BaseList_move_prev(list);

			if (key == KEY_DOWN)
				BaseList_move_next(list);
		}
	}
	return NULL;
}

#endif
