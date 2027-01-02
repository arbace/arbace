/* Our own writing (one-typeof-0102): what a cast to a type said by typeof writes is nothing, so that the local that gets such a constant is known, as gcc 15.2 -O2 has it: a call that is an error
 * stands behind it, and was refused (xdp_metalen_invalid, include/net/xdp.h of Linux 7.3.11). A type that writes is refused-typeof-const.c.
 * nobj-opts: -O2
 */
typedef unsigned char u8; typedef unsigned long ul;
struct crate { u8 kind; u8 room; };
union bin { struct crate c; unsigned short both; };
extern void wrong(void) __attribute__((error("no constant")));
#define ROOM typeof(((struct crate *)0)->room)
static inline int past(ul n) { ul most; most = (ROOM)((((ROOM)1 << 7) - 1) + ((ROOM)1 << 7)); if (!__builtin_constant_p(most)) wrong(); return n > most; }
int over(ul n) { return past(n); }
int both(ul n) { ul most; most = (typeof(((union bin *)0)->both))-1; if (!__builtin_constant_p(most)) wrong(); return n > most; }
