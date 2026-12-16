#include <stdio.h>
#include <stdint.h>
#include <conio.h>
#include <windows.h>

#include "h/macros.h"

#define CONSOLE_IMPLEMENTATION
#include "h/console.h"

#define LIST_DEFAULT_CAPACITY 16

typedef struct {
	uint16_t id;
	const char *name;

} ListItem;

typedef struct {
	Console *console;
	ListItem *items;
	uint16_t size;
	uint16_t capacity;
	uint16_t width;
	uint16_t height;
	uint16_t attr;
	uint16_t selected_attr;
	uint16_t selected_index;

} List;

// =============================================================================
// @@@ + List_create
// =============================================================================
List List_create()
{
	return (List) {
		.items    = malloc(sizeof(ListItem) * LIST_DEFAULT_CAPACITY),
		.size     = 0,
		.capacity = LIST_DEFAULT_CAPACITY,
	};
}

// =============================================================================
// @@@ + List_free
// =============================================================================
void List_free(List *list)
{
	if (list->items)
		free(list->items);

	list->items = NULL;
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
	Console_textattr(list->console, list->attr);

	char *str = malloc(list->width);

	for (uint16_t i = 0; i < list->size; i++)
	{
		ListItem *item = list->items + i;

		memset(str, ' ', list->width);
		memcpy(
			str + 1,
			item->name,
			strlen(item->name) > list->width - 2
				? list->width - 2
				: strlen(item->name)
		);

		printf("%-.*s\n", list->width, str);
	}

	free(str);
}

int main()
{
	system("cls");

	Console console = Console_create();
	Console_mem_fill(&console, " ", 0x07);
	Console_render(&console);

	ListItem items[] = {
		{1, "Far Cry"},
		{2, "Firewatch"},
		{3, "Grand Theft Auto - San Andreas"},
		{4, "minecraft-1.17.1.fabric.optifine.voxel.rei.wthit"},
		{5, "Mirrors Edge"},
		{6, "Mirrors Edge - Catalyst"},
		{7, "over the hill"},
		{8, "Portal 2"},
		{9, "Quake Enhanced"},
		{10, "Shadow Tactics - Blades of the Shogun"},
		{11, "Shadow Tactics Blades of the Shogun - Aiko's Choice"},
		{12, "Stray"},
		{13, "Submerged"},
		{14, "The Witness"},
		{15, "Vector"},
	};

	List list = {
		.console        = &console,
		.items          = malloc(sizeof(ListItem) * LIST_DEFAULT_CAPACITY),
		.size           = 0,
		.capacity       = LIST_DEFAULT_CAPACITY,
		.width          = 32,
		.height         = 12,
		.attr           = 0x3f,
		.selected_attr  = 0x0F,
		.selected_index = 0,
	};

	for (int i = 0; i < sizeof(items) / sizeof(*items); i++)
	{
		List_add(&list, &items[i]);
	}

	List_render(&list);

	List_free(&list);
	Console_mem_free(&console);

	// _getch();

	return 0;
}