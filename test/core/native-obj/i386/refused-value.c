/* nobj-opts-i386: -m16 -march=i386 -mregparm=3 -Os
   nobj-refused: an aggregate by value in an object for i386 */
struct two { int a, b; }; struct two swap (struct two t) { struct two r = { t.b, t.a }; return r; }
