#if defined bool || defined static_assert || defined thread_local || defined alignas || defined alignof || defined constexpr || defined typeof || defined typeof_unqual || defined auto
#error a keyword is a macro
#endif
#if bool || static_assert || thread_local || alignas || alignof || constexpr || typeof || typeof_unqual || auto
#error a keyword is not 0 in #if
#endif
#undef bool
#define constexpr const
int main(void) { bool b = 4; constexpr int c = b; return c - 1; }
