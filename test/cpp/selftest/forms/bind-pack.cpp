// std: gnu++26 (clang only: g++ 15.2 has no pack in a structured binding)
// text: {:binding-pack 1}
template <typename T> int f() {
    int arr[4] = {1, 2, 3, 4};
    auto [a, ...b, c] = arr;
    return c;
}
int main() { return f<int>() == 4 ? 0 : 1; }
