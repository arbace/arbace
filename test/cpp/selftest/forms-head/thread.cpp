// std: gnu++20
// queue 872: GNU's __thread keeps its spelling; extern and static beside it
extern __thread int a;
__thread int a = 0;
static __thread int b = 1;
thread_local int c = 2;
int main()
{
    return a + b + c - 3;
}
