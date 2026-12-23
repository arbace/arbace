struct m { char c; int i __attribute__((packed)); long l; };
static int f(const int *p) { return *p; }
int main(void) { struct m v = {1, 7, 2}; return f(&v.i) != 7 || __builtin_offsetof(struct m, i) != 1; }
