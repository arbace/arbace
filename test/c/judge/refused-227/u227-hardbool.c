typedef char __attribute__ ((__hardbool__ (0x5a, 0xa5))) hbool;
int main (void) { hbool b = 1; unsigned char c; __builtin_memcpy (&c, &b, 1); return c != 0xa5; }
