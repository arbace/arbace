struct s { int a; int z; };
#define z a
int k =
#undef z
0;
int f(struct s v) { return v.z; }
int main(void) { return 0; }
