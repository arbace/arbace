// std: gnu++20
// queue 872: a specifier of a lambda in decltype is not the declaration's
decltype([]() consteval { return 0; }()) v1 = 0;
decltype([]() constexpr { return 0; }()) f() { return 0; }
int main() { return v1 + f(); }
