/*******************************************************************************
#####                   ########################################################
#####    DECLARATION    ########################################################
#####                   ########################################################
*******************************************************************************/

#ifndef LIST_H__
#define LIST_H__

#define BASE_LIST_IMPLEMENTATION
#include "base-list.h"

typedef struct List {
	BaseList base; // !!! IMPORTANT !!! base should be an object, not pointer to the onject.
	WCHAR   *title;
	WCHAR   *line_buff;
	uint16_t width;
	uint16_t height;
	uint16_t frame_attr;
	uint16_t title_attr;
	short    thumb_index_pos;
	COORD    pos;

} List;

// public API
//----------------------------------------------------------------------------------
List* List_create_ref      (Console *console);
List  List_create          (Console *console);
void  List_set_width       (List *list, uint16_t width);
void  List_set_height      (List *list, uint16_t height);
void  List_set_pos         (List *list, short x, short y);
void  List_render          (List *list);
void  List_update_scrollbar(void *target, int thumb_index_pos);

#define List_free(__list)                      BaseList_free((__list))
#define List_add(__list, __id, __name)         BaseList_add((__list), (__id), (__name))
#define List_listen(__list)                    BaseList_listen((__list))
#define List_set_attr(__list, __attr)          BaseList_set_attr((__list), (__attr))
#define List_set_selected_attr(__list, __attr) BaseList_set_selected_attr((__list), (__attr))
#define List_set_render_item(__list, __fn)     BaseList_set_render_item((BaseList*)(__list), (__fn))
#define List_is_empty(__list)                  BaseList_is_empty((BaseList*)__list)

#define List_set_frame_attr(__list, __attr)    (__list)->frame_attr = (__attr)
#define List_set_title_attr(__list, __attr)    (__list)->title_attr = (__attr)
#define List_set_title(__list, __title)        (__list)->title = (__title)
//----------------------------------------------------------------------------------
// End of public API

#endif

/*******************************************************************************
#####                      #####################################################
#####    IMPLEMENTATION    #####################################################
#####                      #####################################################
*******************************************************************************/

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
// @@@ + List_create_ref
// =============================================================================
List* List_create_ref(Console *console)
{
	BaseList base = BaseList_create(console);

	static List list = { 0 };

	static WCHAR line_buff[LINE_BUFF_SIZE];

	list.base            = base;
	// list.title           = L"Очень длинный заголовокб который не должен поместиться";
	list.title           = L"Menu";
	// list.title = L"";
	list.line_buff       = line_buff;
	list.width           = 32;
	list.height          = 12;
	list.pos             = (COORD){ 0, 0 };
	list.frame_attr      = 0x07;
	list.title_attr      = 0x0A;
	list.thumb_index_pos = -1;

	list.base.pos.X    = list.pos.X + 1;
	list.base.pos.Y    = list.pos.Y + 1;
	list.base.onscroll = List_update_scrollbar;

	List_set_width(&list, list.width);
	List_set_height(&list, list.height);

	return &list;
}

// =============================================================================
// @@@ + List_create
// =============================================================================
List List_create(Console *console)
{
	return *List_create_ref(console);
}

// =============================================================================
// @@@ + List_set_width
// =============================================================================
void List_set_width(List *list, uint16_t width)
{
	BaseList *base = (BaseList*)list;

	list->width = width < 8 ? 8 : width;
	base->width = list->width - 2;
}

// =============================================================================
// @@@ + List_set_height
// =============================================================================
void List_set_height(List *list, uint16_t height)
{
	BaseList *base = (BaseList*)list;

	list->height = height < 3 ? 3 : height;
	base->height = list->height - 2;
}

// =============================================================================
// @@@ + List_set_pos
// =============================================================================
void List_set_pos(List *list, short x, short y)
{
	BaseList *base = (BaseList*)list;

	list->pos = (COORD){ x, y };
	base->pos = (COORD){ x + 1, y + 1 };
}

// =============================================================================
// @@@ + List_render_line
// =============================================================================
static void List_render_line(List *list, int line_index)
{
	BaseList *base = (BaseList*)list;

	WriteConsoleOutputCharacterW(
		base->console->handle,
		list->line_buff,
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
static void List_render_title(List *list)
{
	BaseList *base = (BaseList*)list;

	size_t len = wcslen(list->title) + 2;
	
	if (len > base->width)
		len = base->width;

	swprintf(list->line_buff + 1, len, L" %-*.*ls ", len, len, list->title);

	WriteConsoleOutputCharacterW(
		base->console->handle,
		list->line_buff + 1,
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
	BaseList *base = (BaseList*)list;

	//
	// Решаем сразу 2 проблемы:
	// 1. Уменьшаем размер списка до количества items.
	// 2. Если список пустой, то выставляем корректные значения высоты для базового списка и текущего.
	//
	if (base->height > base->size)
	{
		base->height = base->size;
		list->height = base->height + 2;
	}

	wmemset(list->line_buff, FRAME_HLINE, list->width);
	list->line_buff[0]               = FRAME_TOP_LEFT;
	list->line_buff[list->width - 1] = FRAME_TOP_RIGHT;
	List_render_line(list, 0);

	if (list->title && *list->title)
		List_render_title(list);

	wmemset(list->line_buff, FRAME_HLINE, list->width);	
	list->line_buff[0]               = FRAME_BOTTOM_LEFT;
	list->line_buff[list->width - 1] = FRAME_BOTTOM_RIGHT;
	List_render_line(list, list->height - 1);

	uint8_t overflow = base->height != base->size;

	for (uint16_t i = 0; i < base->height; i++)
	{
		wmemset(list->line_buff, L' ', list->width);
		list->line_buff[0]               = FRAME_VLINE;
		list->line_buff[list->width - 1] = overflow ? FRAME_TRACK : FRAME_VLINE;
		List_render_line(list, i + 1);
	}

	if (!List_is_empty(list))
		BaseList_render(base);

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
				(COORD){
					list->pos.X + list->width - 1, 
					base->pos.Y + list->thumb_index_pos
				},
				&base->console->written
			);

		WriteConsoleOutputCharacterW(
			base->console->handle,
			L"■",
			1,
			(COORD){
				list->pos.X + list->width - 1,
				base->pos.Y + thumb_index_pos
			},
			&base->console->written
		);

		list->thumb_index_pos = thumb_index_pos;
	}
}
#endif
