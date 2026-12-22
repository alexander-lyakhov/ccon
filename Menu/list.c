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
		List_add(&list, items[i].id, items[i].name);
		// list.add(&list, items[i].id, (WCHAR*)items[i].name);
	}

	// List_add(&list, &(ListItem){16, "Unreal Tournament 2004"});

	// List_set_attr(&list, 0x0a);
	List_render(&list);
	List_listen(&list);
	List_free(&list);
	Console_mem_free(&console);
	Console_set_cursor(&console, 1);

	return 0;
}