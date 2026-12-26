struct S { char c; int i __attribute__ ((packed)); };
struct T { char c; int i __attribute__ ((__copy__ (((struct S *) 0)->i))); };
int main (void) { return sizeof (struct T) < sizeof (struct S); }
