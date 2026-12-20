// std: gnu++20
// queue 872: the standard attributes before a declaration kept as its text
// text: {:designator 3}
[[gnu::aligned(64)]] int a[2] = {[1] = 0, [0] = 0};
struct S { char c; [[gnu::aligned(64)]] int m[2] = {[1] = 0, [0] = 0}; };
int main() { [[gnu::aligned(64)]] static int b[2] = {[1] = 0, [0] = 0}; return alignof(a) - 64 + alignof(S) - 64 + alignof(b) - 64; }
