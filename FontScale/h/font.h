#ifndef FONT_H__
#define FONT_H__

	typedef struct {
		char *font_buff;
		char *char_buff;
		char *view_buff;

		uint16_t view_width;
		uint16_t view_height;

	} Font;

	// API
	//---------------------------------------------------

	void* Font_alloc();
	void* Font_load(Font *font, const char *filename);
	void* Font_free(Font *font);
	void* Font_get_view_from_char(Font *font, char ascii);

	//---------------------------------------------------

#endif // FONT_H__

#ifdef FONT_IMPLEMENTATION

	#include <stdint.h>
	#include <assert.h>

	#define CHAR_W 8
	#define CHAR_H 8
	#define SEEK_OFFSET 17
	#define FB_SIZE 768
	#define SCALE_FACTOR 4
	#define BIT_MASK 0b10000000

	#define char2address(ascii) (font)->font_buff + ((ascii) - 32) * CHAR_H

	// =============================================================================
	// @@@ + Font_alloc
	// =============================================================================
	void* Font_alloc()
	{
		Font *font = malloc(sizeof(Font));

		font->font_buff = NULL;
		font->char_buff = NULL;
		font->view_buff = NULL;

		font->view_width = CHAR_W * SCALE_FACTOR;
		font->view_height = CHAR_H * SCALE_FACTOR;

		return font;
	}

	// =============================================================================
	// @@@ + Font_free
	// =============================================================================
	void* Font_free(Font *font)
	{
		if (font)
		{
			if (font->font_buff)
				free(font->font_buff);

			if (font->char_buff)
				free(font->char_buff);

			if (font->view_buff)
				free(font->view_buff);

			font->font_buff = NULL;
			font->char_buff = NULL;
			font->view_buff = NULL;

			free(font);
		}
		return NULL;
	}

	// =============================================================================
	// @@@ + Font_load
	// =============================================================================
	void* Font_load(Font *font, const char *filename)
	{
		if (!font)
			return NULL;

		FILE *fp = fopen(filename, "rb");

		if (!fp)
			return NULL;

		font->font_buff = malloc(FB_SIZE);
		font->char_buff = malloc(CHAR_W * CHAR_H);
		font->view_buff = malloc(font->view_width * font->view_height);

		fseek(fp, SEEK_OFFSET, SEEK_SET); // seek 17 bytes forward

		char byte = 0;

		for(char *p = font->font_buff; ; p++)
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

		return font->font_buff;
	}

	// =============================================================================
	// @@@ - Font_fill_char_buff
	// =============================================================================
	static void* Font_fill_char_buff(Font *font, char ascii)
	{
		if (!font->char_buff) return NULL;

		int index = 0;
		char *p = char2address(ascii);

		for (int row = 0; row < CHAR_H; row++)
		{
			for (int i = 0, mask = BIT_MASK; mask; i++)
			{
				font->char_buff[index++] = (*p & mask) ? '#' : '.';
				mask >>= 1;
			}
			p++;
		}
		return font->char_buff;
	}

	// =============================================================================
	// @@@ - Font_scale
	// =============================================================================
	static void* Font_scale(Font *font)
	{
		assert(font->char_buff != NULL);
		assert(font->view_buff != NULL);

		uint16_t view_index = 0;

		for (uint16_t vy = 0; vy < font->view_height; vy++)
		{
			for (uint16_t vx = 0; vx < font->view_width; vx++)
			{
				uint16_t x = vx / SCALE_FACTOR;
				uint16_t y = vy / SCALE_FACTOR;

				font->view_buff[view_index++] = font->char_buff[y * CHAR_H + x];
			}
		}
		return font->view_buff;
	}

	// =============================================================================
	// @@@ + Font_get_view_from_char
	// =============================================================================
	void* Font_get_view_from_char(Font *font, char ascii)
	{
		Font_fill_char_buff(font, ascii);
		Font_scale(font);

		return font->view_buff;
	}

#endif
