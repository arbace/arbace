// std: gnu++20
// queue 872: an asm label a macro writes, as the C library's headers do
#define ASMNAME(x) __asm__(x)
extern "C" int one() { return 0; }
extern "C" int two() { return 1; }
extern "C" int call() ASMNAME("one");
int main() { return call(); }
