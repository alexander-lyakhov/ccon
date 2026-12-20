#include <stdio.h>
#include <conio.h>
#include <windows.h>

typedef struct List {
	char *name;
	void (*info)(struct List*);

} List;

typedef struct {
	List list;
} FrameList;

void List_info(List *list);
void FrameList_info(List *list);

List List_create(char *name)
{
	return (List) {
		.name = name,
		.info = List_info,
	};
}

void List_info(List *list)
{
	printf("List info: %s\n", list->name);
}

FrameList FrameList_create(char *name)
{
	List list = List_create(name);
	list.info = FrameList_info;

	FrameList el = {
		.list = list,
	};
	return el;
}

void FrameList_info(List *list)
{
	printf("FrameList info: %s\n", list->name);
}

int main()
{
	system("cls");

	List list01 = List_create("List-01");
	List list02 = List_create("List-02");
	FrameList flist01 = FrameList_create("FrameList-01");
	FrameList flist02 = FrameList_create("FrameList-02");

	List *list03 = (void*)&flist01;
	List *list04 = (void*)&flist02;
	// list01.info(&list01);
	List *arr[] = {
		&list01,
		&list02,
		list03,
		list04,
	};

	for (int i = 0; i < 4; i++)
		arr[i]->info(arr[i]);

	/*Child child = Child_create();
	Child_info(&child);*/

	_getch();

	return 0;
}