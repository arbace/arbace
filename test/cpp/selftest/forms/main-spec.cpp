template <class T> int v = 1;
template <> int v<long>;
int main() { return v<long> == 0 ? 0 : 1; }
