#include <stdio.h>
#include <stdint.h>
#include <conio.h>
#include <windows.h>
#include <unistd.h>

#define LIST_IMPLEMENTATION
#include "h/list.h"

#define CONSOLE_IMPLEMENTATION
#include "h/console.h"

typedef struct {
	size_t id;
	char *name;
	char *type;
} Record;

void render_item(BaseList *list, void *_item)
{
	ListItem *item = _item;

	RENDER_ITEM(list, " %-*.*s %3d ",
		list->width - 6,
		list->width - 6,
		(char*)item->name,
		item->id
	);
}

void render_record(BaseList *list, void *_item)
{
	Record *item = _item;

	RENDER_ITEM(list, " %3zu %-*.*s %*.*s ",
		item->id,
		40, 40, (char*)item->name,
		15, 15, (char*)item->type
	);
}

int main()
{
	// SetConsoleOutputCP(CP_UTF8);
	SetConsoleOutputCP(1251);
	system("cls");

	Console console = Console_create();
	Console_set_cursor(&console, 0);
	// Console_mem_fill(&console, " ", 0x07);
	// Console_render(&console);

	char *items[] = {
		"Far Cry",
		"Firewatch",
		"Grand Theft Auto - San Andreas",
		"minecraft-1.17.1.fabric.optifine.voxel.rei.wthit",
		"Mirrors Edge",
		"Mirrors Edge - Catalyst",
		"over the hill",
		"Portal 2",
		"Quake Enhanced",
		"Shadow Tactics - Blades of the Shogun",
		"Shadow Tactics Blades of the Shogun - Aiko's Choice",
		"Stray",
		"Submerged",
		"The Witness",
		"Vector",
		"Far Cry",
		"Firewatch",
		"Grand Theft Auto - San Andreas",
		"minecraft-1.17.1.fabric.optifine.voxel.rei.wthit",
		"Mirrors Edge",
		"Mirrors Edge - Catalyst",
		"over the hill",
		"Portal 2",
		"Quake Enhanced",
		"Shadow Tactics - Blades of the Shogun",
		"Shadow Tactics Blades of the Shogun - Aiko's Choice",
		"Stray",
		"Submerged",
		"The Witness",
		"Vector",
		"Вектор",
	};

	List *list = List_create_ref(&console, render_item);
	// list->base.render_item = render_item;
	// list->base.console = &console;

	// BaseList base = BaseList_create(&console);
	// base.console = &console;

	for (uint32_t i = 0; i < sizeof(items) / sizeof(*items); i++)
	{
		ListItem item = {i, items[i]};
		// Record item = {i, items[i], i & 1 ? "Action" : "Strategy"};
		List_add(list, &item);
	}

	// return 0;

	// List_add(&list, &(ListItem){16, "Unreal Tournament 2004"});

	// List_set_attr(list, 0x07);
	// List_set_selected_attr(list, 0x3F);
	// List_set_frame_attr(list, 0x0B);
	// List_set_width(list, 64);
	// List_set_height(list, 22);
	// List_set_title(list, L"Numbers");
	// List_set_title_attr(list, 0xA0);
	// List_set_pos(list, 10, 10);

	// BaseList_set_pos(&base, 48, 1);

	List_set_pos(list, 1, 1);
	// List_set_render_item(list, render_item);
	List_render(list);
	// BaseList_render(&base);

	const ListItem *item = List_listen(list);

	if (item)
		printf("id = %d, name = %s", item->id, (char*)item->name);
	// BaseList_listen(&base);

	List_free(list);
	// BaseList_free(&base);

	Console_mem_free(&console);
	Console_set_cursor(&console, 1);

	return 0;
}