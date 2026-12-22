// std: gnu++20
// queue 872: a directive before the body, without braces, of each statement that has one
// text: {:directive 7}
int loop(int n)
{
    int a[2] = {1, 2};
#pragma acc loop
    for (int i = 0; i < n; i++)
#pragma acc loop
        for (int j = 0; j < n; j++)
            a[0]++;
    for (int x : a)
#pragma acc loop
        n += x;
    return n;
}
int rest(int n)
{
    while (n > 5)
#define STEP 1
        n -= STEP;
    do
#undef STEP
#define STEP 2
        n -= STEP;
    while (n > 3);
    if (n == 3)
#undef STEP
#define STEP 10
        n += STEP;
    else
#undef STEP
#define STEP 20
        n += STEP;
    switch (n)
#undef STEP
#define STEP 30
    case 13: n += STEP;
L:
#undef STEP
#define STEP 40
    n += STEP;
    if (n < 0)
        goto L;
    return n;
}
int main() { return loop(2) == 9 && rest(7) == 83 ? 0 : 1; }
