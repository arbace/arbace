template <class T> int s(T) { return 1; } int s(char) { return 9; } template <class F> int d(F) { return 1; }
int main() { return d(&s); } // error: no matching function for call
