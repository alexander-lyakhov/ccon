#ifndef STATE_H__
#define STATE_H__

#include <stdint.h>
#include "font.h"

typedef struct {
	char *font_buff;
	char *message;
	uint8_t use_color;
	uint8_t use_rgb;

} State;

// Functions API
//----------------------------------------------------------------------------------
void State_free(State *state);
//----------------------------------------------------------------------------------
// End of functions API

#ifdef STATE_IMPLEMENTATION

// =============================================================================
// @@@ + State_free
// =============================================================================
void State_free(State *state)
{
	if (state->message)
		free(state->message);

	state->font_buff = Font_free();
	state->message   = NULL;
}

#endif
#endif
