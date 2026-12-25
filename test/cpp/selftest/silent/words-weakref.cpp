// cpp-words-2-1224 (the dropped words' wref): GNU's weakref("target") makes the name a weak reference to the target, called
// through it, its address null when nothing defines the target (before, dropped: the ordinary name, an undefined function)
extern "C" int printf(const char *, ...); typedef unsigned long ul;
extern "C" int real1() { return 4; } static int wr() __attribute__((weakref("real1"))); static int wn() __attribute__((weakref("nosuch"))); int main() { printf("%d %d\n", wr(), &wn == nullptr); }
