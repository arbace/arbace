// an object of a named section is reached by the linker's names of its ends (GNU ld's __start_set)
static int one_of __attribute__((section("set"))) = 1;
extern int __start_set[];
static int f(const int *p) { int s = *p; __start_set[0] = 7; return s * 10 + *p; }
int main(void) { return f(&one_of) != 17; }
