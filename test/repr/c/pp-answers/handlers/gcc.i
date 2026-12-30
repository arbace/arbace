struct window;
void key(struct window *w, int detail);
void click(struct window *w, int detail);
void menu_key(struct window *w, int detail);
void (*const plain[])(struct window *, int) = { [key_EVENT] = & key, [click_EVENT] = & click };
void (*const menu[])(struct window *, int) = { [key_EVENT] = & menu_key, [click_EVENT] = & click };
