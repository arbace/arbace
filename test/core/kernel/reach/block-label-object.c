/* keep: other_obj */
extern int obj;
static inline int asks(void) { if (1) { extern int obj asm("other_obj"); return obj; } return 0; }
int asked(void) { return obj; }
