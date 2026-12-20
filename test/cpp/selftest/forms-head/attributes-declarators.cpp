// std: gnu++20
// queue 872: declarators with attributes of their own in one statement: the statement is text; an attribute on the declarator of a type
// defined there stands before the type
// text: {:attribute 10, :attr 1, :record 3, :overlap 6}
struct S5 { char c; int i; } s5 __attribute__((aligned(64)));
enum E5 { a5 } e5 __attribute__((aligned(16)));
struct S6 { char c; } s6 [[gnu::aligned(64)]], *s7;
typedef struct { int v; } T6 __attribute__((aligned(64)));
int f()
{
    int c = 0, d __attribute__((unused));
    int e __attribute__((aligned(16))) = 0, g = 0;
    int h = 0, i = 0, j __attribute__((aligned(32))) = 0;
    for (int x = 0, y __attribute__((aligned(16))) = 0; x < 2; x++)
        c += y;
    if (int a = c, b __attribute__((aligned(16))) = 0; a + b)
        return a + b;
    static int k = 0, l __attribute__((used)) = 0;
    struct L { char c; } m __attribute__((aligned(64)));
    return c + e + g + h + i + j + k + l + (alignof(m) != 64);
}
struct T
{
    struct S2 { char c; } a2, b2 __attribute__((aligned(16)));
    struct { char c; } a3, b3 [[gnu::aligned(16)]], c3;
    int m() { struct S4 { char c; } a4, b4 alignas(16); return (alignof(b4) != 16) + (alignof(a4) != 1); }
};
struct S8 { char c; } a8, b8 __attribute__((aligned(16)));
extern int q, r __attribute__((weak));
int q = 0, r = 0;
int main()
{
    struct S9 { char c; } a9, b9 __attribute__((aligned(16)));
    T t;
    int c, d __attribute__((unused));
    c = 0;
    return f() + c + (alignof(s5) != 64) + (alignof(e5) != 16) + (alignof(s6) != 64) + (alignof(T6) != 64) + (s7 != nullptr) + t.m() + (alignof(t.b2) != 16) + (alignof(t.b3) != 16) + (alignof(b8) != 16) + (alignof(b9) != 16)
         + (alignof(a9) != 1) + q + r;
}
