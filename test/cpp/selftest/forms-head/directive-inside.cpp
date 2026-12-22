// std: gnu++20
// queue 872: a directive inside one declaration: between declarators, enumerators, elements, parameters, after a class's name
// text: {:directive 3, :record 1, :overlap 2}
int a = 0,
#define B 1
    b = B - 1,
#undef B
#define B 2
    c = B - 2;
#undef B
enum E {
    e1 = 0,
#define V 5
    e2 = V,
#undef V
#define V 7
    e3 = V
#undef V
};
int arr[] = {0,
#define V 1
    V
#undef V
    , 2};
int f(int x
#define V 3
    , int y = V
#undef V
) { return x + y; }
struct P
#define V 4
{
    int m = V;
};
int main()
{
    int r = 0,
#undef V
#define V 5
        s = V;
    P p;
    return a + b + c + e2 - 5 + e3 - 7 + arr[1] - 1 + f(0) - 3 + p.m - 4 + r + s - 5;
}
