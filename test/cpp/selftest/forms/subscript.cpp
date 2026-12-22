// std: gnu++23
struct M {
    int d[9];
    int &operator[](int a, int b) { return d[a * 3 + b]; }
    int &operator[]() { return d[0]; }
    int &operator[](int a) { return d[8]; }
};
int main() {
    M m{};
    m[1, 2] = 7;
    m[] = 3;
    return m.d[5] == 7 && m.d[0] == 3 && m.d[8] == 0 ? 0 : 1;
}
