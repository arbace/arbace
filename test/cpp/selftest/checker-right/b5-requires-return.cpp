template <class T> struct C { int v; C &operator++(int) requires (sizeof(T) == 1) { return *this; } C operator++(int) requires (sizeof(T) == 4) { return *this; } };
int main() { }
