// std: gnu++23
decltype(auto{0}) da = 1;
int main() { decltype(auto(1)) db = da; return da - db; }
