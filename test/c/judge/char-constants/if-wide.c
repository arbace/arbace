#if L'\xffffffff' > 0 || L'\x80000000' != -2147483647 - 1
#error wchar_t is an int
#endif
#if L'a' != 97 || L'\x7fffffff' != 2147483647
#error the others
#endif
#if U'\xffffffff' != 4294967295 || U'\x1' - 2 < 0 || u'\x1' - 2 < 0
#error char32_t and char16_t are unsigned
#endif
int main(void) { return 0; }
