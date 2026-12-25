template <class T> concept Bg = sizeof(T) > 1; template <class T> concept Al = alignof(T) > 1; template <class T> struct Out { operator int() requires Bg<T> { return 1; } operator int() requires Al<T> { return 2; } }; int main() { Out<int> o; int a = o; return a; }
// error: ambiguous
