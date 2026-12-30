/* nobj-opts-i386: -m16 -march=i386 -mregparm=3 -Os
   nobj-refused: an automatic object aligned to 16 in an object for i386: room */
void take (char *); void unit (void) { _Alignas (16) char room[20]; take (room); }
