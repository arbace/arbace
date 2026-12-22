// std: gnu++20
// queue 872: every place a declaration can stand in, for kept-text.ae, which keeps each in turn as its text; written as the printer writes
struct P
{
    int x;
    int y;
    explicit operator bool() const
    {
        return x;
    }
};
int zero()
{
    return 0;
}
[[gnu::aligned(64)]] int a = 1;
alignas(32) int b = 2;
__attribute__((aligned(16))) static int c = 3;
[[gnu::noinline]] [[nodiscard]] int d()
{
    return 4;
}
extern "C" [[gnu::aligned(64)]] int e;
extern "C" int e = 5;
extern "C" int f()
{
    return 6;
}
extern "C"
{
int g = 7;
int h();
}
template <class T>
[[gnu::aligned(64)]] int i = 8;
template <class T>
struct Q
{
    T m;
    [[gnu::packed]] T n;
    static T s;
    template <class U>
    U k(U u)
    {
        return u;
    }
    friend int d();
    friend struct P;
};
template <class T>
T Q<T>::s = 9;
template <>
struct Q<char>
{
    int only;
};
namespace n
{
int j = 10;
typedef int I;
using J = int;
enum K { k0, k1 };
}
static int l() asm("l_label");
static int l()
{
    return 11;
}
struct R
{
    const union
    {
        int ua;
    };
    static constexpr const int q = 12;
    int w : 3;
    R() : ua(1), w(1)
    {
    }
    ~R()
    {
    }
};
int main()
{
    [[maybe_unused]] int o = 1;
    [[gnu::aligned(64)]] static int oo = 2;
    for (int p = 1; p < 1; p++)
        zero();
    for (P p{1, 2}; p.x < 1; p.x++)
    {
    }
    if (P p{1, 2}; p.x)
        o = 3;
    if (P p{1, 2})
        o = 4;
    else
        return 1;
    while (P p{0, 2})
        return 2;
    switch (P p{1, 2}; p.x)
    {
    case 1:
        break;
    default:
        return 3;
    }
    switch (int s = 1)
    {
    case 1:
        break;
    default:
        return s;
    }
    int t[2] = {1, 2};
    for (int u : t)
        o = u;
    goto after;
after:
    int v = 5;
    {
        struct L
        {
            int z;
        };
        L z{6};
        v = z.z;
    }
    auto y = [](int yy) {
        int yyy = yy;
        return yyy;
    };
    return y(v) - 6;
}
