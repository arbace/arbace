struct s { struct { struct { int a[2]; } d; } b; } v;
#define a b.c
#define c d.a[0]
int main(void) { return v.a; }
