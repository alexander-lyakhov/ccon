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
	RENDER_ITEM(list, L" %-*.*ls %3d ",
		list->width - 7,
		list->width - 7,
		(WCHAR*)item->name,
		item->id
	);
}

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

	List *list = List_create_ref(&console);
	// list->base.render_item = render_item;
	// list->base.console = &console;

	// BaseList base = BaseList_create(&console);
	// base.console = &console;

	/*for (int i = 0; i < sizeof(items) / sizeof(*items); i++)
	{
		List_add(list, items[i].id, items[i].name);
		// BaseList_add(&base, items[i].id, items[i].name);
	}*/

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
	// List_set_render_item(list, render_item);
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