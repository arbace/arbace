int main (void) { constexpr double c = 2.5; return (int) __builtin_roundeven (c) + __builtin_signbit (__builtin_roundeven (-0.25)) * 10; }
