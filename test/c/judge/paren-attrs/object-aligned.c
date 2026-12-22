int (__attribute__((aligned(64))) x);
int main(void) { return __alignof__(x) != 64; }
