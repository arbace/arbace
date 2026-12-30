/* Our own writing. nobj-refused: its address is taken */
extern void note(const void *);
static inline __attribute__((always_inline)) void here(void) { note(__builtin_return_address(0)); }
void (*held)(void) = here;
void outer(void) { here(); }
