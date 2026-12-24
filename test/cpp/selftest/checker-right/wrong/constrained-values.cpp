template <class T> concept P = requires(T a) { *a; }; int k; template <P auto... Xs> int n() { return 1; } int main() { return n<1, 2>(); } // error: no matching function
