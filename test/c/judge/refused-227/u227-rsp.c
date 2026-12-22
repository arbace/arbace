int main (void) { register void *sp __asm__ ("rsp"); return sp == 0; }
