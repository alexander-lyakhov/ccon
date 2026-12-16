#ifndef MACROS_H__
#define MACROS_H__

#define LOOP_FOR (n) for (size_t __index = 0; __index < (value); __index++)

#define LOOP_TO(n, it) __LOOP_TO((n), it,)
#define __LOOP_TO(n, it, __)  do {\
    for (int __##it = 0; __##it < (n); __##it++) {

#define LOOP_FROM(n, it) __LOOP_FROM((n), it,)
#define __LOOP_FROM(n, it, __)  do {\
    for (int __##it = (n); __##it > 00; __##it--) {

#define END_LOOP }} while(0);

#define PUSH_ADDR(addr) void *tmp = (addr);
#define  POP_ADDR(addr) (addr) = tmp;
#define  INC_LINE(addr) (addr) += console->width;

#define INIT_RAND srand(time(NULL))
#define RAND(range) (rand() % range)

typedef enum _KEYS {
	KEY_LEFT   = 75,
	KEY_RIGHT  = 77,
	KEY_UP     = 72,
	KEY_DOWN   = 80,
	KEY_ENTER  = 13,
	KEY_ESCAPE = 27,
	KEY_SPACE  = 32
} KEYS;

#endif
