// std: gnu++20
// queue 872: what an #include brought in prints as its line, in a class, a namespace, a body and a switch; its declarations not again
struct S
{
    int a = 1;
#include "members.inc"
    int b = 4;
};
namespace n
{
#include "members.inc"
}
int f(int x)
{
    int r = 0;
#include "members.inc"
    switch (x)
    {
    case 1:
        r = first;
        break;
#include "cases.inc"
    default:
        r = 9;
    }
    return r;
}
int main()
{
    S s;
    return s.a + s.first + s.second + s.b == 10 && n::first == 2 && f(1) == 2 && f(2) == 3 && f(3) == 9 ? 0 : 1;
}
