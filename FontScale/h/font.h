#ifndef FONT_H__
#define FONT_H__

// API
//------------------------------------------------------------------------------
void* Font_load(const char *filename);
void* Font_free();
//------------------------------------------------------------------------------
//

#ifdef FONT_IMPLEMENTATION

#define DEFAULT_CHAR_W 8
#define DEFAULT_CHAR_H 8
#define CHAR_W 16
#define CHAR_H 16
#define SEEK_OFFSET 17
#define DEFAULT_FB_SIZE 768
#define TARGET_FB_SIZE 3072

static char *font_buff = NULL;

// =============================================================================
// @@@ + Font_load
// =============================================================================
void* Font_load(const char *filename)
{
	FILE *fp = fopen(filename, "rb");

	if (!fp) return NULL;

	fseek(fp, SEEK_OFFSET, SEEK_SET); // seek 17 bytes forward

	font_buff = malloc(TARGET_FB_SIZE);

	char byte = 0;

	for(uint16_t *p = (uint16_t*)font_buff; ; p += 2)
	{
		int byte = fgetc(fp);

		if (byte == EOF) break;

		*p = 0;

		for (int i = 0; i < DEFAULT_CHAR_W; i++)
		{
			char bit = (byte & 128) ? 1 : 0;

			*p <<= 1;
			*p |= bit;

			*p <<= 1;
			*p |= bit;
			
			byte <<= 1;
		}
		
		*(p + 1) = *p;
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
	
	font_buff = NULL;

	return font_buff;
}

#endif
#endif
