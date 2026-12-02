#ifndef DEFS_H__
#define DEFS_H__

#define SEEK_OFFSET 17
#define DEFAULT_FB_SIZE 768
#define TARGET_FB_SIZE 3072
#define DEFAULT_CHAR_W 8
#define DEFAULT_CHAR_H 8
#define CHAR_W 16
#define CHAR_H 16
#define SCROLL_CHAR_WIDTH 8

#define BIT_MASK 0b1000000000000000
#define ON_BIT '#'
#define NO_BIT '.'
#define ON_BIT_ATTR 0x07
#define NO_BIT_ATTR 0x08
#define DELAY 33300

#define char2view(ascii) (uint16_t*)state->font_buff + ((ascii) - 32) * CHAR_H
#define eq(a, b) !strcmp((a), (b))

#endif
