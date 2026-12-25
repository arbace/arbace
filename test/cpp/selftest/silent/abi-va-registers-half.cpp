// c-va-align-1224: a class of 16 bytes whose only part is one double, in one register: in memory it takes two slots
struct alignas(16) D { double a; };
long f(int n, ...);
int main() { return f(2, 1, 2, D{2}, 1.5) != 0; }
