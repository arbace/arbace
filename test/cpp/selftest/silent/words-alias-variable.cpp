// cpp-words-2-1224 (the dropped words' alv): GNU's alias("t") on a variable refused by name, the C lowering's aliases being functions' (before, dropped: an undefined reference)
extern "C" int printf(const char *, ...); typedef unsigned long ul; typedef decltype(nullptr) np;
extern "C" int v1 = 5; extern "C" int b1 __attribute__((alias("v1"))); int main() { v1++; printf("%d %d\n", b1, (void *)&v1 == (void *)&b1); }
