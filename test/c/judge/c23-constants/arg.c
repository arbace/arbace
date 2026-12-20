#define K(x) _Generic(x, bool: 1, int: 2, void *: 3, default: 4)
#define ID(x) x
int main(void) { return (K(true) != 1) + (K(nullptr) != 4) * 2 + (K(ID(false)) != 1) * 4 + (K(ID(ID(nullptr))) != 4) * 8; }
