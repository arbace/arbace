/* c-words-1224: section-weak-a.c's other unit (adfca's s9b). */
#define S(n) __attribute__ ((section (n)))
S ("ov") int w1 = 100;
S ("ov") static int priv __attribute__ ((used)) = 6;
extern int __start_ov[];
int other (void) { return w1 + __start_ov[0]; }
