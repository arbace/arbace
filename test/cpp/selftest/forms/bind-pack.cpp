// std: gnu++26
// text: 1
template <typename T> int f() {
    int arr[4] = {1, 2, 3, 4};
    auto [a, ...b, c] = arr;
    return c;
}
int main() { return f<int>() == 4 ? 0 : 1; }
