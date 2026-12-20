// std: gnu++20
// queue 872: a declaration that an #include ends is its tokens in the file and the line, once
// text: {:unplaced 2, :directive 1}
int g(int x)
#include "braces.inc"
int c =
#include "zero.inc"
;
int d = 0;
struct S
{
    int m =
#include "zero.inc"
    ;
    int f()
#include "brace0.inc"
    int k = 0;
};
int main()
{
    int l =
#include "zero.inc"
    ;
    S s;
    return l + c + g(0) + d + s.m + s.f() + s.k;
}
