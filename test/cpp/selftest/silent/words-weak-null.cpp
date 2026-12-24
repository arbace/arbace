// cpp-words-2-1224 (ab0c's w1): a weak variable the unit does not define, its address maybe null: no constant as a bool, a
// condition, under ! or && (12bca87c7f had folded it to true: b 1, the if entered); values by hand, queued for g++
extern "C" int printf(const char *, ...);
extern int ew __attribute__((weak)); extern "C" int t1() { return 5; } static int w2() __attribute__((weakref("t1")));
bool b = &ew; int main() { printf("%d %d\n", b, &ew ? 1 : 0); if (&ew) printf("bad\n"); if (!&ew) printf("ok\n"); printf("%d\n", &ew && ew); }
