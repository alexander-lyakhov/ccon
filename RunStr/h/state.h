#ifndef STATE_H__
#define STATE_H__

#include <stdint.h>

typedef struct {
	char *font_buff;
	char *message;
	uint8_t use_color;

} State;

// Function prototypes
//----------------------------------------------------------------------------------
void State_free(State *state);
//----------------------------------------------------------------------------------
// End of function prototypes

#ifdef STATE_IMPLEMENTATION

// =============================================================================
// @@@ + State_free
// =============================================================================
void State_free(State *state)
{
	if (state->font_buff)
		free(state->font_buff);

	if (state->message)
		free(state->message);

	state->font_buff = NULL;
	state->message   = NULL;
}

#endif
#endif
