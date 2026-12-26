struct __attribute__ ((packed, aligned (2))) P { char c; int i; };
struct __attribute__ ((copy ((struct P *) 0))) Q { char c; int i; };
int main (void) { return sizeof (struct Q) != sizeof (struct P); }
