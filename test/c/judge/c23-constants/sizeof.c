#define T true
#define N nullptr
int main(void) { return (sizeof(T) != 1) + (sizeof(N) != 8) * 2 + (sizeof(+T) != 4) * 4 + (_Alignof(typeof(N)) != 8) * 8; }
