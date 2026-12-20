#ifndef LIST_H__
#define LIST_H__

#define BASE_LIST_IMPLEMENTATION
#include "base-list.h"

typedef struct List {
	BaseList base;
	uint16_t width;
	uint16_t height;
	COORD pos;
	void* (*add)(struct BaseList *list, int id, WCHAR *name);

} List;

// public API
//----------------------------------------------------------------------------------
List    List_create    ();
void    List_free      (List *list);
void*   List_add       (List *list, int id, WCHAR *name);
void    List_render    (List *list);
void    List_scroll    (List *list, int offset_index);
void    List_select    (List *list, uint16_t attr, int selected_index);
void    List_move_next (List *list);
void    List_move_prev (List *list);
uint8_t List_listen    (List *list);
//----------------------------------------------------------------------------------
// End of public API

#endif // End of LIST_H__

// #define LIST_IMPLEMENTATION
#ifdef LIST_IMPLEMENTATION

List List_create()
{
	BaseList base = BaseList_create();

	List list = {
		.base   = base,
		.width  = LIST_WIDTH,
		.height = 12,
		.pos    = { 4, 4 },
		.add    = BaseList_add,
	};

	list.base.width  = list.width - 2;
	list.base.height = list.height - 2;
	list.base.pos.X  = list.pos.X + 1;
	list.base.pos.Y  = list.pos.Y + 1;

	return list;
}

void List_free(List *list)
{
	if (list)
		BaseList_free(&list->base);
}

void* List_add(List *list, int id, WCHAR *name)
{
    // wprintf(L"List_add. Item: id = %3d, name = %s\n", id, name);
	return BaseList_add(&list->base, id, name);
}

void List_render(List *list)
{
	BaseList_render(&list->base);
}

uint8_t List_listen(List *list)
{
	return BaseList_listen(&list->base);
}

#endif
