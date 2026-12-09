#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <conio.h>
#include <windows.h>


#define ARRAY_SIZE(arr) sizeof(arr) / sizeof(*arr)

typedef union {
	int    i;
	float  f;
	double d;
	char*  s;
	
} TableCellData;

typedef struct Field {
	void (*get)(struct TableCell*);
	TableCellData data;

} TableCell;


int    TableCell_geti(TableCell *cell) { return cell->data.i; }
float  TableCell_getf(TableCell *cell) { return cell->data.f; }
double TableCell_getd(TableCell *cell) { return cell->data.d; }
char*  TableCell_gets(TableCell *cell) { return cell->data.s; }

typedef struct {
	char *title;
	char *format_title;
	char *format_value;
	uint16_t width;

} TableHeader;
/*
typedef struct {
	const char *title;
	float value;

} TableRow;
*/
typedef struct {
	TableHeader *header;
	uint16_t cols;
	uint16_t rows;
	uint16_t width;
	char *title;
	char *row_separator;
} Table;

#define Column_init(T, p, column) \
	TableHeader *header = malloc(sizeof(TableHeader) + sizeof(T)); \
	header->title = column.title; \
	header->format = column.format; \
	header->width = column.width; \
	T *p = (void*)(header + 1); \

#define Column_print(p) \
	do { \
		TableHeader *column = (TableHeader*)p - 1; \
		printf("%-*s\n", column->width, column->title); \
		printf(column->format, column->width, *p); \
	} while(0); \

// =============================================================================
// @@@ + th_print
// =============================================================================
void th_print(TableHeader *th, int size)
{
	for (int i = 0; i < size; i++)
	{
		printf(th[i].format_title, th[i].width, th[i].title);
	}
}

// =============================================================================
// @@@ + Table_print_header
// =============================================================================
void Table_print_header(Table *table)
{
	TableHeader *th = table->header;

	for (int i = 0; i < table->cols; i++)
		printf(th[i].format_title, th[i].width, th[i].title);
}

// =============================================================================
// @@@ + Table_print_separator
// =============================================================================
void Table_print_separator(Table *table)
{
	printf("\n%.*s",
		table->width,
		table->row_separator
	);
}

// =============================================================================
// @@@ + Table_print_rows
// =============================================================================
void Table_print_rows(Table *table)
{
	for (int row_index = 0; row_index < table->rows; row_index++)
	{
		// TableRow *row = table->rows[row_index];

		for (int col_index = 0; col_index < table->cols; col_index++)
		{
			// printf(table->header[col].format_value, row[col_index].)
		}
	}
}

// =============================================================================
// @@@ + Table_print
// =============================================================================
void Table_print(Table *table)
{
    // printf("%s", table->title);
    // Table_print_separator(table);
	Table_print_header(table);
	Table_print_separator(table);
	// Table_print_rows(table);
}

// =============================================================================
// @@@ + Table_init
// =============================================================================
void Table_init(Table *table)
{
	for (int i = 0; i < table->cols; i++)
		table->width += table->header[i].width;
	
	table->row_separator = malloc(table->width);
	memset(table->row_separator, '-', table->width);
}

// =============================================================================
// @@@ + Table_free
// =============================================================================
void Table_free(Table *table)
{
	if (table->row_separator)
		free(table->row_separator);

	table->row_separator = NULL;
}

int main()
{
	system("cls");

	TableHeader header[] = {
		{
			.title  = "Service",
			.width  = 16,
			.format_title = "%-*s",
			.format_value = "%*s",
		},
		{
			.title  = "Price",
			.width  = 16,
			.format_title = "%*s",
			.format_value = "%*.2f",
		}
	};

	/*TableRow rows[] = {
		{
			.title = "Квартплата",
			.value = 539,
		},
		{
			.title = "Газ",
			.value = 135.37,
		},
		{
			.title = "Доставка газа",
			.value = 90.99,
		},
		{
			.title = "ЭлектроЭнергия",
			.value = 246.24,
		}
	};*/

	TableCell fields[] = {
		{
			.get = TableCell_gets,
			.data = {.s = "Квартплата"}
		},
	};

	Table table = {
		.header        = header,
		.cols          = ARRAY_SIZE(header),
		.rows          = ARRAY_SIZE(rows),
		.width         = 0,
		.title         = "Payments",
		.row_separator = NULL,
	};

	Table_init(&table);

	Table_print(&table);

	Table_free(&table);

	return 0;
}