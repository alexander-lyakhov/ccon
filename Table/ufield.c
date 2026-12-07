#include <stdio.h>
#include <conio.h>
#include <windows.h>

typedef union {
	int    i;
	float  f;
	double d;
	char*  s;
	
} UField;

typedef struct Field {
	void (*print)(struct Field*);
	UField value;
} Field;

void print_int(Field *f) {
	printf("%d\n", f->value.i);
}

void print_float(Field *f) {
	printf("%.2f\n", f->value.f);
}

void print_double(Field *f) {
	printf("%.2f\n", f->value.d);
}

void print_string(Field *f) {
	printf("%s\n", f->value.s);
}

int main()
{
	system("cls");

	UField list[] = {
		{.i = 12 },
		{.f = 3.14f },
		{.d = 9.81 },
		{.s = "Hello" },
	};

	Field f1 = {
		.print = print_int,
		.value = {.i = 8}
	};
	Field f2 = {
		.print = print_float,
		.value = {.f = 3.14f}
	};
	Field f3 = {
		.print = print_double,
		.value = {.d = 9.81}
	};
	Field f4 = {
		.print = print_string,
		.value = {.s = "Hello"}
	};

	f1.print(&f1);
	f2.print(&f2);
	f3.print(&f3);
	f4.print(&f4);


	return 0;
}