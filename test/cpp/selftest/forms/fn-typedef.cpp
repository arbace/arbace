// std: gnu++17
typedef int F(int);
typedef int G();
using H = int() const;
extern F f;
F g;
struct S {
    virtual F p = 0;
    virtual decltype(f) r = 0;
    virtual G z;
    H h;
    F m;
    static F st;
    friend F q;
private:
    int v = 5;
};
struct T : S {
    int p(int a) override { return a; }
    int r(int a) override { return a - 1; }
};
int f(int a) { return a + 1; }
int g(int a) { return a + 2; }
int S::z() { return 3; }
int S::h() const { return 4; }
int S::m(int a) { return a + v; }
int S::st(int a) { return a; }
int q(int a) { T t; return t.v + a; }
int main() {
    F f;
    T t;
    S &s = t;
    return f(1) == 2 && g(1) == 3 && s.p(7) == 7 && s.r(7) == 6 && s.z() == 3 && s.h() == 4 && s.m(1) == 6 && S::st(9) == 9 && q(1) == 6 ? 0 : 1;
}
