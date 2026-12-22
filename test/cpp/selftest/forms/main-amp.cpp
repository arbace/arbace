struct V { int d[2]; auto &at(int i) { return d[i]; } };
int bump(int &x) { return ++x; }
template <class T> void set(T &&x) { x = 9; }
int main() { V v{{1, 2}}; set(v.at(0)); return v.d[0] == 9 ? 0 : 1; }
