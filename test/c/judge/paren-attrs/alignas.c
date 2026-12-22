/* queue 873: several alignment specifiers on one declaration: the strictest counts */
_Alignas(16) _Alignas(8) int x;
_Alignas(double) _Alignas(16) int y;
_Alignas(16) _Alignas(double) int z;
_Alignas(8) _Alignas(16) _Alignas(4) char c;
int main(void) { return (__alignof__(x) != 16) + 2 * (__alignof__(y) != 16) + 4 * (__alignof__(z) != 16) + 8 * (__alignof__(c) != 16); }
struct s { char a; _Alignas(8) _Alignas(4) char b; _Alignas(double) _Alignas(2) char c; };
_Static_assert(__builtin_offsetof(struct s, b) == 8 && __builtin_offsetof(struct s, c) == 16, "members");
