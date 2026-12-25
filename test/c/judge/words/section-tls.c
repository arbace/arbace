/* c-words-1224: a thread-local object in a section of its own, which ci's block cannot hold: refused by name. */
static _Thread_local int t __attribute__ ((section ("tl"), used)) = 1;
extern int __start_tl[];
int main (void) { return t - 1 + (__start_tl == 0); }
