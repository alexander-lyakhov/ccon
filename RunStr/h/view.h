#ifndef VIEW_H__
#define VIEW_H__

#include <minwindef.h>
#include "state.h"

typedef struct {
	char *start;
	char *end;

} BuffLine;

typedef struct {
	WORD *start;
	WORD *end;

} AttrLine;

typedef struct View {
	BuffLine  buff_lines[CHAR_H];
	AttrLine  attr_lines[CHAR_H];
	State    *state;
	char     *current_char;
	uint16_t *current_char_view;
	uint16_t  current_char_mask;
	uint16_t  width;
	uint16_t  tail;
	uint16_t  size;
	uint16_t  cell_count;
	void      (*scroll)(struct View*);

} View;

// Function prototypes
//----------------------------------------------------------------------------------
void View_scroll_solid (View *view);
void View_scroll_split (View *view);
void View_update       (View *view);
//----------------------------------------------------------------------------------
// End of function prototypes

#ifdef VIEW_IMPLEMENTATION

	// =============================================================================
	// @@@ + View_scroll_solid
	// =============================================================================
	void View_scroll_solid(View *view)
	{
		uint16_t width = view->width;

		for (int line_index = 0; line_index < CHAR_H; line_index++)
		{
			BuffLine *buff_line = &view->buff_lines[line_index];
			AttrLine *attr_line = &view->attr_lines[line_index];

			memmove(
				buff_line->start + 0,
				buff_line->start + 1,
				width - 1
			);

			uint16_t bit = view->tail
				? 0
				: view->current_char_view[line_index] & view->current_char_mask;

			*buff_line->end = bit ? ON_BIT : NO_BIT;

			for (int i = 0; i < view->width; i++)
			{
				*(attr_line->start + i) = *(buff_line->start + i) == ON_BIT
					? ON_BIT_ATTR
					: NO_BIT_ATTR;
			}
		}
	}

	// =============================================================================
	// @@@ + View_scroll_split
	// =============================================================================
	void View_scroll_split(View *view)
	{
		for (int line_index = 0; line_index < CHAR_H; line_index++)
		{
			BuffLine *buff_line = &view->buff_lines[line_index];
			AttrLine *attr_line = &view->attr_lines[line_index];

			for (int char_index = 0; char_index < view->cell_count; char_index++)
			{
				memmove(
					buff_line->start + char_index * (CHAR_W + 1) + 0, // line.start + char_index * CHAR_W + char_index + 0,
					buff_line->start + char_index * (CHAR_W + 1) + 1, // line.start + char_index * CHAR_W + char_index + 1,
					CHAR_W - 1
				);

				char *edge = buff_line->start + char_index * (CHAR_W + 1) + CHAR_W;
				*(edge - 1) = *(edge + 1);
			}

			uint16_t bit = view->tail
				? 0
				: view->current_char_view[line_index] & view->current_char_mask;

			*buff_line->end = bit ? ON_BIT : NO_BIT;

			for (int i = 0; i < view->width; i++)
			{
				if (*(buff_line->start + i) == ON_BIT)
					*(attr_line->start + i) =  ON_BIT_ATTR;
				
				if (*(buff_line->start + i) == NO_BIT)
					*(attr_line->start + i) =  NO_BIT_ATTR;
			}
		}
	}

	// =============================================================================
	// @@@ + View_update
	// =============================================================================
	void View_update(View *view)
	{
		State *state = view->state;

		//
		// Move to next character
		//
		if (!view->current_char_mask)
		{
			view->current_char++;

			if (*view->current_char == 0)
			{
				view->tail = view->cell_count
					? view->cell_count * CHAR_W
					: view->width;

				// sprintf(app->console->buff, "tail: %3d", view->tail);
			}

			view->current_char_mask = BIT_MASK;
			view->current_char_view = char2view(*view->current_char);
		}

		//
		// Scroll one pixel left
		//
		view->scroll(view);
		// sprintf(app->console->buff, "tail: %3d", view->tail);

		if (view->tail)
		{
			if (--view->tail)
				view->current_char = view->state->message - 1;
		}
		view->current_char_mask >>= 1;
	}
#endif
#endif
