/* nobj-opts-i386: -m16 -march=i386 -mregparm=3 -Os
   nobj-refused: whose declaration has the attribute stdcall */
extern int away (int, int) __attribute__ ((stdcall)); int calls (int a) { return away (a, 1); }
