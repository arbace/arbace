// std: gnu++20
// queue 872: lines of a block comment that look like conditionals are the comment's, at the top level and in a body
/*
#if 0
*/
int a = 1;
int b /*
#else
*/ = 2;
struct S
{
    int m = 3;
    /*
#endif
    */
    int n = 4;
};
int f(int x /*
#if 1
*/)
{
    int y = x;
    /*
#else
    */
    y += 1;
    return y /*
#endif
    */ - 1;
}
int main()
{
    /*
#if 0
    */
    S s;
    const char *c = "/*";
    int k = c[1] - '*';
    /* R"( */
    return (a != 1) + (b != 2) + (s.m != 3) + (s.n != 4) + f(0) + k;
}
