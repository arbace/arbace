constexpr bool ev() { if consteval { return true; } else { return false; } } static_assert(!ev()); int main() { }
// error: static assertion failed
