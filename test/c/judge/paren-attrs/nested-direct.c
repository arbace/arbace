int (__attribute__((unused)) (__attribute__((aligned(16))) x));
int sub(int a, int b) { return a - b; }
int (__attribute__((unused)) (__attribute__((hot)) twice))(int a) { return a + a; }
int call(int (__attribute__((unused)) (__attribute__((noinline)) *f))(int, int)) { return f(1, 1); }
int main(void) { return x + twice(0) + call(sub) + (__alignof__(x) != 16) + (int)(sizeof(int (__attribute__((unused)) (__attribute__((aligned(8))) *))) - 8); }
