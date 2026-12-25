// cpp-words-2-1224 (ab0c's l1): weakref with alias("t1") and weakref("t1"), weak variables defined and not, a later weak
// declaration, asm labels of a variable, a template's local static and an inline variable (12bca87c7f: invalid redefinition of
// function 't1' at the link); values by hand, queued for g++
extern "C" int printf(const char *, ...);
extern "C" int t1() { return 5; } static int w1() __attribute__((weakref, alias("t1"))); static int w2() __attribute__((weakref("t1")));
extern "C" int ev __attribute__((weak)); extern "C" int ev; int dv __attribute__((weak)) = 6; extern int ew; extern int ew __attribute__((weak)); extern "C" const int ck = 4; extern "C" int un; int un = 8; extern int si asm("si_sym"); int si = 2; template <class T> int tf(T x) { static int q asm("tf_q") = 3; return q + x; }
inline int iv asm("iv_sym") = 9; int *pw = &ew; bool b = &ew; int main() { printf("%d %d\n", w1(), w2()); printf("%d %d %d %d %d %d %d %d\n", dv, &ew == nullptr, pw == nullptr, b, ck, un, si, iv); if (&ew) ew = 3; printf("%d\n", tf(1)); }
