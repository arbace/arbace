// std: gnu++17
// text: {:template-args 1, :global-name 1}
namespace N { struct S; }
int bar(N::S *p);
int &ref(N::S *p);
namespace N {
    template <typename T> int foo(const S &s, T x);
    template <typename T> bool operator==(const S &a, T b);
    struct S {
        friend int foo<>(const S &s, int x);
        friend bool operator==<>(const S &a, int b);
        friend int (::bar)(S *p);
        friend int &::ref(S *p);
    private:
        int v = 3;
    };
    template <typename T> int foo(const S &s, T x) { return s.v + x; }
    template <typename T> bool operator==(const S &a, T b) { return a.v == b; }
}
int bar(N::S *p) { return p->v; }
int &ref(N::S *p) { return p->v; }
int main() {
    N::S s;
    ref(&s) = 4;
    return foo(s, 1) == 5 && s == 4 && bar(&s) == 4 ? 0 : 1;
}
