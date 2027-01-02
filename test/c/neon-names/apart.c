/* A typedef's name where it is no type, or is one still: the returned function's parameters, `__auto_type` among other words, the names in an
   assembler statement, a member before a colon, an old-style parameter's enumeration. A lighthouse's log: `lamp` a type of 16 bytes and `fog`
   one of 2. Each assertion is gcc 15.2.0's answer, on aarch64; the numbers are the same on x86-64. Own code. */
typedef char lamp[16];
typedef short fog;
#define SAME(a, b) _Static_assert ((a) == (b), "")
#define TYPES _Static_assert (sizeof (lamp) == 16 && sizeof (fog) == 2, "")

/* of a function that gives back a function's address, the parameters nearest its name are its own; the others' names end with their parentheses */
static int quiet (int nights) { return nights; }
int (*keeper (int nights)) (int fog) { fog left = nights; TYPES; return left > 0 ? quiet : 0; }
int (*(*relief (int lamp)) (int nights)) (int fog) { fog left = (lamp) - 1; SAME (sizeof (lamp), 4); return left ? keeper : 0; }
int (*stairs (char fog)) [sizeof (fog)] { static int steps[2]; SAME (sizeof (fog), 1); SAME (sizeof (*stairs (1)), 8); return fog ? &steps : 0; }
TYPES;

/* the name of __auto_type's variable begins behind its value, whatever stands beside the word */
int settled (void) { const __auto_type fog = (fog) 3 + 4; static __auto_type lamp = sizeof (lamp); SAME (sizeof (fog), 4); SAME (sizeof (lamp), 8); return (fog) - (int) lamp; }
int polished (void) { __auto_type lamp __attribute__ ((aligned (2 * sizeof (lamp)))) = (char) sizeof (lamp); SAME (_Alignof (lamp), 32); SAME (sizeof (lamp), 1); return lamp; }

/* an operand's name and a label in an assembler statement */
int wired (int n) { __asm__ ("" : [fog] "+r" (n) : [lamp] "r" (sizeof (lamp))); TYPES; return n; }
int lost (int n) { __asm__ goto ("" : : [at] "r" (n) : "memory" : home, fog, lamp); n++; fog: n++; lamp: n++; home: TYPES; return n; }

/* GNU's old designator */
struct post { int lamp, fog; } posts[] = { { lamp: sizeof (lamp), fog: 3 }, [2] = { fog: 1, } };
SAME (sizeof (posts), 24);

/* what an old-style parameter's declaration declares is the function's, its body's too, and ends with it */
int roster (who, hours) enum { day, fog } who; int (*hours)[fog + 2]; { SAME (sizeof (*hours), 12); return (fog) - who; }
fog between = (fog) -1;
int again (who) struct { enum { day, lamp = 5 } at; } *who; { SAME (lamp, 5); return (lamp) - who->at; }
TYPES;

/* a parameter is declared behind its attributes, as a variable is */
int lens (char lamp __attribute__ ((vector_size (sizeof (lamp) / 2))), int (*after)[sizeof (lamp)]) { SAME (sizeof (lamp), 8); SAME (sizeof (*after), 32); return lamp[0]; }
TYPES;
