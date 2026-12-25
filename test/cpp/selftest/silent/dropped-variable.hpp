// a structured binding of namespace scope is not built; its initializer runs in g++ and clang++
extern "C" int printf(const char *, ...); struct P { int a, b; }; inline P mk(int i) { printf("mk %d\n", i); return {i, i + 1}; }
static auto [a, b] = mk(1);
