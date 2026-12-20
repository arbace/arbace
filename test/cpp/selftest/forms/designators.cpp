// std: gnu++20
// text: {:designator 4}
union U { int a; float b; };
struct X { int x; int y; };
struct Y { int z; };
struct P { X a; int b; };
struct Z { int q; };
int ov(Y v) { return 1; }
int ov(Z v) { return 2; }
enum { A, B, C };
U u = {.b = 1.0f};
U w{.b = 2.0f};
X x = {.x = 1, .y = 2};
X x2{.y = 3};
int arr[3] = {[A] = 1, [B] = 2, [C] = 3};
X d = {
#if 1
    .x = 1,
#endif
    .y = 2 };
template <int N, int M> struct NN { static constexpr const int v = N; };
X t = {.x = NN<1, 2>::v, .y = 2};
P e{.a{1, 2}, .b = 4};
int (*fs[])() = {[]() { return 1; }, [] { return 2; }};
template <typename T> int dep() { T t = {.x = 4, .y = 5}; return t.y; }
int main() {
    U l = {.b = 3.0f};
    X n[2] = {{.x = 1, .y = 2}, {.x = 3, .y = 4}};
    return u.b == 1.0f && d.y == 2 && t.y == 2 && e.a.y == 2 && w.b == 2.0f && x.y == 2 && x2.y == 3 && arr[C] == 3 && l.b == 3.0f && n[1].y == 4 && ov({.q = 1}) == 2 && ov(Y{.z = 1}) == 1 && dep<X>() == 5 && fs[1]() == 2 ? 0 : 1;
}
