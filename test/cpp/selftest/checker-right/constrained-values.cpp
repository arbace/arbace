template <class T> concept I = requires(T a) { a % 2; }; template <class T> concept P = requires(T a) { *a; }; template <I auto... Xs> int n() { return 1; } template <P auto... Xs> int n() { return -1; } int f() { return n<1, 2>(); }
int main() { }
