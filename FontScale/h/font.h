#ifndef FONT_H__
#define FONT_H__

// API
//------------------------------------------------------------------------------
void* Font_load(const char *filename);
void* Font_free();
void* Font_fill_char_buff(char ascii);
//------------------------------------------------------------------------------
//

#ifdef FONT_IMPLEMENTATION

#define CHAR_W 8
#define CHAR_H 8
#define SEEK_OFFSET 17
#define FB_SIZE 768
#define SCALE_FACTOR 2
#define BIT_MASK 0b10000000

#define char2address(ascii) font_buff + ((ascii) - 32) * CHAR_H

static char *font_buff = NULL;
static char *char_buff = NULL;
static char *view_buff = NULL;

// =============================================================================
// @@@ + Font_load
// =============================================================================
void* Font_load(const char *filename)
{
	FILE *fp = fopen(filename, "rb");

	if (!fp) return NULL;

	fseek(fp, SEEK_OFFSET, SEEK_SET); // seek 17 bytes forward

	font_buff = malloc(FB_SIZE);
	char_buff = malloc(CHAR_W * CHAR_H);
	view_buff = malloc(CHAR_W * SCALE_FACTOR * CHAR_H * SCALE_FACTOR);

	char byte = 0;

	for(char *p = font_buff; ; p++)
	{
		int byte = fgetc(fp);

		if (byte == EOF) break;

		*p = 0;

		for (int i = 0; i < CHAR_W; i++)
		{
			char bit = (byte & BIT_MASK) ? 1 : 0;

			*p <<= 1;
			*p |= bit;
			
			byte <<= 1;
		}
	}

	fclose(fp);

	return font_buff;
}

// =============================================================================
// @@@ + Font_free
// =============================================================================
void* Font_free()
{
	if (font_buff)
		free(font_buff);

	if (char_buff)
		free(char_buff);

	if (view_buff)
		free(view_buff);
	
	font_buff = NULL;
	char_buff = NULL;
	view_buff = NULL;

	return font_buff;
}

// =============================================================================
// @@@ + Font_fill_char_buff
// =============================================================================
void* Font_fill_char_buff(char ascii)
{
	// printf("%c\n", ascii);

	if (!char_buff) return NULL;

	int index = 0;
	char *p = char2address(ascii);

	for (int row = 0; row < CHAR_H; row++)
	{
		for (int i = 0, mask = BIT_MASK; mask; i++)
		{
			char_buff[index++] = (*p & mask) ? '#' : ' ';
			mask >>= 1;
		}
		p++;
	}
	return char_buff;
}

// =============================================================================
// @@@ + Font_scale
// =============================================================================
void* Font_scale()
{
}

#endif
#endif
