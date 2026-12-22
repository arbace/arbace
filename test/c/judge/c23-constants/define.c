#define true 5
#define nullptr ((char *)0)
int main(void) { return _Generic(true, int: 0, default: 1) + (true != 5) + _Generic(nullptr, char *: 0, default: 2); }
