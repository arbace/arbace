#define S(x) #x
#define T(x) S(x)
int main(void) { const char *a = S(true), *b = T(nullptr); return !(a[0] == 't' && a[4] == 0 && b[0] == 'n' && b[7] == 0); }
