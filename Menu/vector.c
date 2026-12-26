#include <stdio.h>
#include <conio.h>
#include <windows.h>

#define DEFAULT_CPACITY 16

typedef struct {
	void  *data;
	size_t count;
	size_t capacity;
	size_t type_size;

} Vector;

void Vector_add_item(Vector *v, void *value);

#define Vector_add(v, value) do {                                                \
	if ((v)->type_size == 0)                                                     \
		(v)->type_size = sizeof(value);                                          \
                                                                                 \
	if ((v)->data == NULL)                                                       \
		(v)->data = malloc(DEFAULT_CPACITY * (v)->type_size);                    \
		                                                                         \
	memcpy((v)->data + (v)->type_size * (v)->count++, (char*)(value), (v)->type_size ); \
} while(0)                                                                       \

Vector Vector_create()
{
	Vector v = {
		.data      = NULL,
		.count     = 0,
		.capacity  = 0,
		.type_size = 0,
	};
	return v;
}

void Vector_add_item(Vector *v, void *value)
{
	if (v->data == NULL)
		v->data = malloc(DEFAULT_CPACITY * v->type_size);

	// ((int*)v->data)[v->count++] = value;

	memcpy(
		v->data + sizeof(value) * v->count++,
		value,
		v->type_size
	);
}

void Vector_print(Vector *v)
{
	for (int i = 0; i < v->count; i++)
		printf("%d\n", ((int*)v->data)[i]);
}

int main()
{
	system("cls");

	Vector v = Vector_create();

	Vector_add(&v, 10);
	Vector_add(&v, 20);
	Vector_add(&v, 30);
	Vector_add(&v, 40);
	Vector_add(&v, 50);

	Vector_print(&v);

	// _getch();

	return 0;
}