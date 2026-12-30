/* A window's handlers: a family's name goes before the event's, and the plain window's family has no name. */
#define HANDLER(family, event) void family ## ## event(struct window *w, int detail)
#define ENTRY(family, event) [event ## _EVENT] = & family ## ## event
struct window;
HANDLER(, key);
HANDLER(, click);
HANDLER(menu_, key);
void (*const plain[])(struct window *, int) = { ENTRY(, key), ENTRY(, click) };
void (*const menu[])(struct window *, int) = { ENTRY(menu_, key), ENTRY(, click) };
