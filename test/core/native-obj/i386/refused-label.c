/* nobj-opts-i386: -m16 -march=i386 -mregparm=3 -Os
   nobj-refused: core.label-addr: a label's address */
int depth (int i) { static void *t[] = { &&deep, &&low }; if (i > 5) goto deep; if (i > 3) goto low; return t[i & 1] != 0; deep: return 1; low: return 2; }
