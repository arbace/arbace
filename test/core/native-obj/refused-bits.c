/* Our own writing (khost-1226): a local whose writes may set a bit the assertion doesn't allow.
 * nobj-refused: a call of never is reached
 */
extern void never(void) __attribute__((__error__("an assertion")));
static inline unsigned mixed(unsigned bowl, const unsigned spices) { if (!(spices < 8)) never(); return bowl * 10 + spices; }
unsigned soup(unsigned bowl, _Bool salt) { int spices = 1; if (salt) spices = 4; spices ^= 8ul; return mixed(bowl, spices); }
