// std: gnu++20
// queue 872: where a kept text begins and ends: the attributes of any kind before it, an empty macro before its ;, a body's }, several declarators
// text: {:designator 6, :explicit 1, :type 1, :GCCAsmStmt 1, :overlap 1}
#define END
#define NOTHING(x)
int a[2] = {[0] = 0, [1] = 0} END;
int b = 0;
int c[2] = {[0] = 0, [1] = 0} NOTHING(1) /* c */ ;
[[maybe_unused]] alignas(32) int d[2] = {[0] = 0, [1] = 0};
[[gnu::aligned(32)]] __attribute__((unused)) static int e[2] = {[0] = 0, [1] = 0};
int g = 0, h = 0, i[2] = {[0] = 0, [1] = 0};
int fails = 0;
struct T
{
    explicit(true) T(int) { }
    __extension__ int z = 0;
    __attribute__((noreturn)) void loop() { for (;;) ; }
    __attribute__((cold)) void count() { fails += 0; }
    int m[2] = {[0] = 0, [1] = 0} END;
    int n = 0;
};
int once = 0;
void run()
{
    struct S *p = nullptr;
    __asm("" : : "r"(p));
    int k[2] = {[0] = 1, [1] = 1} END;
    once += k[0];
}
int main()
{
    T t(1);
    t.count();
    run();
    return a[0] + b + c[1] + (alignof(d) != 32) + (alignof(e) != 32) + g + h + i[1] + t.z + t.m[0] + t.n + fails + once - 1;
}
