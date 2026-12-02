#ifndef MACROS_H__
#define MACROS_H__

#define CURSOR_INIT(env) CONSOLE_CURSOR_INFO cursorInfo; GetConsoleCursorInfo((env)->console->handle, &cursorInfo);
#define CURSOR_HIDE(env) cursorInfo.bVisible = 0; SetConsoleCursorInfo((env)->console->handle, &cursorInfo);
#define CURSOR_SHOW(env) cursorInfo.bVisible = 1; SetConsoleCursorInfo((env)->console->handle, &cursorInfo);

#define LOOP_FOR (__value) for (size_t index = 0; index < (__value); index++)

#define LOOP_TO(__n, __it) __LOOP_TO(__n, __it,)
#define __LOOP_TO(__n, __it, __)  do {\
    for (int __##__it = 0; __##__it < (__n); __##__it++) {

#define LOOP_FROM(__n, __it) __LOOP_FROM(__n, __it,)
#define __LOOP_FROM(__n, __it, __)  do {\
    for (int __##__it = __n; __##__it > 00; __##__it--) {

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
