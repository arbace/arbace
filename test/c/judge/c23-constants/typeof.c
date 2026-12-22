#define F false
#define N nullptr
int main(void) { typeof(F) f = 7; typeof(N) n = nullptr; return (f != 1) + (n != 0) * 2; }
