template <class T> struct C { int f(int) requires (sizeof(T) == 1) { return 1; } char f(int) requires (sizeof(T) == 1) { return 1; } }; int main() { } // error: cannot be overloaded
