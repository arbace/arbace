#define ROW(a, b) { a, b },
int m[][2] = {
    ROW(1, 2)
#define ROW2 ROW(3, 4)
    ROW2
#undef ROW2
    { 5, 6 }
};
int main(void) { return m[2][1] - 6; }
