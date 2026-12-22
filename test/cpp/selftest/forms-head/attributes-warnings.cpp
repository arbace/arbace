// std: gnu++20
// queue 872: attributes that only a compiler's warnings read; the forms may leave them out, counted (`:dropped`)
enum E { a [[deprecated]], b __attribute__((deprecated)) = 3 };
struct [[nodiscard]] R { int r; };
void g(const char *f, ...) __attribute__((format(printf, 1, 2)));
int f(int x [[maybe_unused]], int) __attribute__((warn_unused_result));
int f(int, int) { return 0; }
int main()
{
    int n = 0, two[] = {1, 2};
    for ([[maybe_unused]] int i : two)
        n++;
    try { n -= 2; } catch ([[maybe_unused]] int e) { }
    goto L;
L: __attribute__((unused));
    switch (n)
    {
    case 1:
        n++;
        __attribute__((fallthrough));
    case 2:
        n++;
    }
    [[maybe_unused]] auto [r] = R{0};
    return n + f(0, 0);
}
