// std: gnu++26
// C++26 (P1061): the pinned g++ 15.2 may not have it, clang has.
// text: 1
template <typename T> int f() {
    int arr[4] = {1, 2, 3, 4};
    auto [a, ...b, c] = arr;
    return c;
}
int main() { return f<int>() == 4 ? 0 : 1; }
