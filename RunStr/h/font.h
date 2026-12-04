#ifndef FONT_H__
#define FONT_H__

#include <stdint.h>

// API
//------------------------------------------------------------------------------
void* Font_load(const char *filename);
//------------------------------------------------------------------------------
//

#ifdef FONT_IMPLEMENTATION

#include "defs.h"
#include "state.h"

// =============================================================================
// @@@ + Font_load
// =============================================================================
void* Font_load(const char *filename)
{
	FILE *fp = fopen(filename, "rb");

	if (!fp) return NULL;

	fseek(fp, SEEK_OFFSET, SEEK_SET); // seek 17 bytes forward

	// state->font_buff = malloc(TARGET_FB_SIZE);
	char *font_buff = malloc(TARGET_FB_SIZE);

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

#endif
#endif
