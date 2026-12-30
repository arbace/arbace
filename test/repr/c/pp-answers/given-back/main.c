/* Generated names for a library's header: it must leave __COUNTER__ and __LINE__ as it found them, there or not. */
#define JOIN(a, b) a ## b
#define UNIQUE(name) JOIN2(name, __COUNTER__)
#define JOIN2(a, b) JOIN(a, b)
#undef __INCLUDE_LEVEL__
int UNIQUE(first), UNIQUE(second);
#pragma push_macro("__INCLUDE_LEVEL__")
#pragma push_macro("__COUNTER__")
#pragma push_macro("__LINE__")
#undef __COUNTER__
#undef __LINE__
#pragma push_macro("__LINE__")
#define __INCLUDE_LEVEL__ 0
#if defined __LINE__ || defined __COUNTER__
#error the header's own part has neither
#endif
#pragma pop_macro("__LINE__")
#ifdef __LINE__
#error away when it was pushed the second time
#endif
#pragma pop_macro("__LINE__")
#pragma pop_macro("__COUNTER__")
#pragma pop_macro("__INCLUDE_LEVEL__")
#ifdef __INCLUDE_LEVEL__
#error away before the header
#endif
int UNIQUE(third) = __LINE__;
