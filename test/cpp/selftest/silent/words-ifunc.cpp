// cpp-words-2-1224 (the dropped words' ifun): GNU's ifunc refused by name, resolved at load time, which the core's link does not do (g++ refuses it on musl; before, dropped)
extern "C" int printf(const char *, ...); typedef unsigned long ul; typedef decltype(nullptr) np;
extern "C" { int one() { return 1; } int (*res())() { return one; } int im() __attribute__((ifunc("res"))); } int main() { printf("%d\n", im()); }
