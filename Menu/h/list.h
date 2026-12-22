#ifndef LIST_H__
#define LIST_H__

#define BASE_LIST_IMPLEMENTATION
#include "base-list.h"

typedef struct List {
	BaseList base;
	WCHAR *title;
	uint16_t width;
	uint16_t height;
	uint16_t attr;
	uint16_t selected_attr;
	uint16_t frame_attr;
	uint16_t title_attr;
	short    thumb_index_pos;
	COORD pos;
	void* (*add)(void  *list, int id, WCHAR *name);

} List;

// public API
//----------------------------------------------------------------------------------
List    List_create          ();
void    List_free            (List *list);
void*   List_add             (List *list, int id, WCHAR *name);
void    List_render          (List *list);
void    List_update_scrollbar(void *target, int thumb_index_pos);
uint8_t List_listen          (List *list);
//----------------------------------------------------------------------------------
// End of public API

#endif // End of LIST_H__

// #define LIST_IMPLEMENTATION
#ifdef LIST_IMPLEMENTATION

#define FRAME_TOP_LEFT     0x250C /* ┌ */
#define FRAME_TOP_RIGHT    0x2510 /* ┐ */
#define FRAME_BOTTOM_LEFT  0x2514 /* └ */
#define FRAME_BOTTOM_RIGHT 0x2518 /* ┘ */
#define FRAME_HLINE        0x2500 /* ─ */
#define FRAME_VLINE        0x2502 /* │ */
#define FRAME_TRACK        0x2591 /* ░ */
#define FRAME_THUMB        0x25A0 /* ■ */

// =============================================================================
// @@@ + List_create
// =============================================================================
List List_create()
{
	BaseList base = BaseList_create();

	List list = {
		.base            = base,
		// .title           = L"Очень длинный заголовокб который не должен поместиться",
		// .title           = L"Menu",
		// .title = L"",
		.width           = LIST_WIDTH,
		.height          = 12,
		.pos             = { 4, 4 },
		.add             = BaseList_add,
		.attr            = 0x07,
		.selected_attr   = 0x70,
		.frame_attr      = 0x07,
		.title_attr      = 0x0A,
		.thumb_index_pos = -1,
	};

	list.base.width         = list.width - 2;
	list.base.height        = list.height - 2;
	list.base.pos.X         = list.pos.X + 1;
	list.base.pos.Y         = list.pos.Y + 1;
	list.base.attr          = list.attr;
	list.base.selected_attr = list.selected_attr;
	list.base.onscroll      = List_update_scrollbar;
	
	return list;
}

// =============================================================================
// @@@ + List_free
// =============================================================================
void List_free(List *list)
{
	if (list)
		BaseList_free(&list->base);
}

// =============================================================================
// @@@ + List_add
// =============================================================================
void* List_add(List *list, int id, WCHAR *name)
{
	// wprintf(L"List_add. Item: id = %3d, name = %s\n", id, name);
	return BaseList_add(&list->base, id, name);
}

// =============================================================================
// @@@ + List_render_line
// =============================================================================
static void List_render_line(List *list, int line_index)
{
	BaseList *base = (BaseList*)list;

	WriteConsoleOutputCharacterW(
		base->console->handle,
		base->line_buff,
		list->width,
		(COORD){list->pos.X, list->pos.Y + line_index},
		&base->console->written
	);

	FillConsoleOutputAttribute(
		base->console->handle,
		list->frame_attr,
		list->width,
		(COORD){list->pos.X, list->pos.Y + line_index},
		&base->console->written
	);
}

// =============================================================================
// @@@ + List_render_title
// =============================================================================
void List_render_title(List *list)
{
	BaseList *base = &list->base;

	size_t len = wcslen(list->title) + 2;
	
	if (len > base->width)
		len = base->width;

	swprintf(base->line_buff + 1, len, L" %-*.*ls ", len, len, list->title);

	WriteConsoleOutputCharacterW(
		base->console->handle,
		base->line_buff + 1,
		len,
		(COORD){list->pos.X + 1, list->pos.Y},
		&base->console->written
	);

	FillConsoleOutputAttribute(
		base->console->handle,
		list->title_attr,
		len,
		(COORD){list->pos.X + 1, list->pos.Y},
		&base->console->written
	);
}

// =============================================================================
// @@@ + List_render
// =============================================================================
void List_render(List *list)
{
	BaseList *base = &list->base;

	if (base->height > base->size)
	{
		base->height = base->size;
		list->height = base->height + 2;
	}

	wmemset(base->line_buff, FRAME_HLINE, list->width);
	base->line_buff[0]               = FRAME_TOP_LEFT;
	base->line_buff[list->width - 1] = FRAME_TOP_RIGHT;
	List_render_line(list, 0);

	if (list->title && *list->title)
		List_render_title(list);

	wmemset(base->line_buff, FRAME_HLINE, list->width);	
	base->line_buff[0]               = FRAME_BOTTOM_LEFT;
	base->line_buff[list->width - 1] = FRAME_BOTTOM_RIGHT;
	List_render_line(list, list->height - 1);

	uint8_t overflow = base->height != base->size;

	for (uint16_t i = 0; i < base->height; i++)
	{
		wmemset(base->line_buff, L' ', list->width);
		base->line_buff[0]               = FRAME_VLINE;
		base->line_buff[list->width - 1] = overflow ? FRAME_TRACK : FRAME_VLINE;
		List_render_line(list, i + 1);
	}

	BaseList_render(&list->base);
	List_update_scrollbar(list, 0);
}

// =============================================================================
// @@@ + List_update_scrollbar
// =============================================================================
void List_update_scrollbar(void *target, int thumb_index_pos)
{
	List *list = target;
	BaseList *base = target;

	if (base->height == base->size) return;

	if (list->thumb_index_pos != thumb_index_pos)
	{
		if (list->thumb_index_pos >= 0)
			WriteConsoleOutputCharacterW(
				base->console->handle,
				L"░",
				1,
				(COORD){list->pos.X + list->width - 1, base->pos.Y + list->thumb_index_pos},
				&base->console->written
			);

		WriteConsoleOutputCharacterW(
			base->console->handle,
			L"■",
			1,
			(COORD){list->pos.X + list->width - 1, base->pos.Y + thumb_index_pos},
			&base->console->written
		);

		list->thumb_index_pos = thumb_index_pos;
	}
}

// =============================================================================
// @@@ + List_listen
// =============================================================================
uint8_t List_listen(List *list)
{
	return BaseList_listen(&list->base);
}

#endif
