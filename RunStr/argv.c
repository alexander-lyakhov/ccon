#include "stdio.h"
#include "stdbool.h"
#include "conio.h"
#include "string.h"

#define eq(a, b) !strcmp((a), (b))

void check_args(int argc, char *argv[])
{
	if (argc > 1)
	{
		for (int i = 1; i < argc; i++)
		{
			if (eq(argv[i], "-h") || eq(argv[i], "--help"))
			{
				printf("%-24s %-20s\n", "-h, --help", "Show help");
				printf("%-24s %-20s\n", "-s, --split", "Split indicator");
				printf("%-24s %-20s\n", "-t, --text [text]", "Define text to display");
				continue;
			}

			if (eq(argv[i], "-s") || eq(argv[i], "--split"))
			{
				printf("%s\n", "split");
				continue;
			}

			if (eq(argv[i], "-t") || eq(argv[i], "--text"))
			{
				if (i < argc - 1)
					printf("%s\n", argv[i++ + 1]);
				continue;
			}

			fprintf(stderr, "Unknown argument: %s", argv[i]);
		}
	}
}

int main(int argc, char *argv[])
{
	check_args(argc, argv);

	return 0;
}