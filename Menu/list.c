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

void render_item(BaseList *list, ListItem *item)
{
	RENDER_ITEM(list, " %-*.*s %3d ",
		list->width - 6,
		list->width - 6,
		item->name,
		item->id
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
		{16, "Far Cry"},
		{17, "Firewatch"},
		{18, "Grand Theft Auto - San Andreas"},
		{19, "minecraft-1.17.1.fabric.optifine.voxel.rei.wthit"},
		{20, "Mirrors Edge"},
		{21, "Mirrors Edge - Catalyst"},
		{22, "over the hill"},
		{23, "Portal 2"},
		{24, "Quake Enhanced"},
		{25, "Shadow Tactics - Blades of the Shogun"},
		{26, "Shadow Tactics Blades of the Shogun - Aiko's Choice"},
		{27, "Stray"},
		{28, "Submerged"},
		{29, "The Witness"},
		{30, "Vector"},
		{31, "Вектор"},
	};

	List *list = List_create_ref(&console);
	// list->base.render_item = render_item;
	// list->base.console = &console;

	// BaseList base = BaseList_create(&console);
	// base.console = &console;

	for (int i = 0; i < sizeof(items) / sizeof(*items); i++)
	{
		List_add(list, items[i].id, items[i].name);
		// BaseList_add(&base, items[i].id, items[i].name);
	}

	// List_add(&list, &(ListItem){16, "Unreal Tournament 2004"});

	// List_set_attr(list, 0x07);
	// List_set_selected_attr(list, 0x3F);
	// List_set_frame_attr(list, 0x0B);
	// List_set_width(list, 32);
	// List_set_height(list, 22);
	// List_set_title(list, L"Numbers");
	// List_set_title_attr(list, 0xA0);
	// List_set_pos(list, 10, 10);

	// BaseList_set_pos(&base, 48, 1);

	List_set_pos(list, 1, 1);
	List_set_render_item(list, render_item);
	List_render(list);
	// BaseList_render(&base);

	List_listen(list);
	// BaseList_listen(&base);

	List_free(list);
	// BaseList_free(&base);

	Console_mem_free(&console);
	Console_set_cursor(&console, 1);

	return 0;
}