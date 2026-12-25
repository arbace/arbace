struct s { int q; struct { int y; } b; } v =
#define y b.y
#define ONE 1
{ ONE, .y = 1 };
int main(void)
{
    return v.y
#define TWO 2
        + TWO - 3;
}
