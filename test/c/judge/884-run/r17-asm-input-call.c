static int hit;
int f (void) { hit = 5; return 1; }
int main (void) { __asm__ ("" :: "r" (f ())); return hit; }
