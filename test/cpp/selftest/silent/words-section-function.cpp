// cpp-words-2-1224 (the dropped words' secf): GNU's section("s") on a function refused by name, as on a variable (before, dropped); open until the loader's sections (c-words-1224)
extern "C" int printf(const char *, ...); typedef unsigned long ul; typedef decltype(nullptr) np;
__attribute__((section("myfn"))) void f() {} extern "C" char __start_myfn[], __stop_myfn[]; int main() { printf("%d\n", (char *)(&f) >= __start_myfn && (char *)(&f) < __stop_myfn); }
