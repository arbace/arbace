// std: gnu++17
extern "C" int real_f(int a) { return a + 1; }
extern "C" { int real_v = 5; }
int f(int a) asm("real_f");
extern int v asm("real_v");
int g(int a) __asm__("other_g");
int g(int a) { return a; }
int main() { return f(1) == 2 && v == 5 && g(3) == 3 ? 0 : 1; }
