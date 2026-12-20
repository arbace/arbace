// std: gnu++20
// queue 872: a member's initializer written with = or with braces, its declarator plain or in parentheses; the class tells them apart
// text: {:overlap 1}
struct I { int a[2]; int b; };
int one(int) { return 1; }
int arr[2] = {4, 5};
struct E { int v = 0; E() = default; template <class T> E(T) : v(1) { } template <class T> explicit E(T *) : v(2) { } };
struct P
{
    int (*p)(int) = nullptr;
    int (*const q)(int) = nullptr;
    int (*r)(int){one};
    int (&s)[2] = arr;
    int (*t)[2]{&arr};
    int (w) = 2;
    int (x){3};
    E e = arr;
    E f{arr};
    E (g) = arr;
    E (h){arr};
    int P::*m = nullptr;
    int (P::*k)(){nullptr};
    int b : 3 = 1, c : 3 {2};
    I i = {{1, 2}, 3}, j{{1, 2}, 3};
};
int main()
{
    P o;
    return (o.e.v != 1) + (o.f.v != 2) + (o.g.v != 1) + (o.h.v != 2) + (o.r(0) != 1) + (o.s[1] != 5) + ((*o.t)[0] != 4) + (o.w != 2) + (o.x != 3) + (o.b != 1) + (o.c != 2)
        + (o.i.b != o.j.b);
}
