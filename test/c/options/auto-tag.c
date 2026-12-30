/* c-auto-tag-1227: gcc's __auto_type may define a structure, a union or an enumeration in its initializer, or name one first there, in any -std; C23's auto and
   constexpr may not, nor an __auto_type inside theirs. KW the word, ONE one form alone, IN one of the nested forms. Arbace's own, EPL-1.0. */
#include <stdio.h>
#ifndef KW
#define KW __auto_type
#endif
#ifdef IN
int main(void)
{
#if IN == 0
	auto v = ({ __auto_type w = sizeof(struct { int a; }); w; });
#elif IN == 1
	auto v = ({ int w = sizeof(struct { int a; }); w; });
#elif IN == 2
	__auto_type v = ({ auto w = sizeof(struct { int a; }); w; });
#elif IN == 3
	__auto_type v = ({ constexpr int w = sizeof(struct { int a; }); w; });
#elif IN == 4
	/* the inner auto is over before the structure */
	__auto_type v = ({ auto w = 1; sizeof(struct { int a; }) + w; });
#elif IN == 5
	constexpr int v = 4; struct S { int a; } s = { 1 };
#elif IN == 6
	constexpr int v = sizeof(struct { int a; });
#elif IN == 7
	const auto v = sizeof(union U *);
#endif
	printf("%d\n", (int)v);
	return 0;
}
#else
int main(void)
{
	long sum = 0;
#if !defined ONE || ONE == 0
	{ KW v = sizeof(struct { _Static_assert(sizeof(int) == 4, "int"); int a, b; }) + 1; sum += v; }
#endif
#if !defined ONE || ONE == 1
	{ KW v = sizeof(struct S { int a[3]; }); struct S s = { { 1, 2, 3 } }; sum += v + s.a[2]; }
#endif
#if !defined ONE || ONE == 2
	{ KW v = (union { int a; char b; }) { 7 }; sum += v.a; }
#endif
#if !defined ONE || ONE == 3
	{ KW v = sizeof(enum { A = 3, B }); sum += v + B; }
#endif
#if !defined ONE || ONE == 4
	{ KW v = sizeof(struct first *); sum += v; }
#endif
#if !defined ONE || ONE == 5
	{ KW v = ({ struct { int a, b; } s = { 5, 6 }; s.a * s.b; }); sum += v; }
#endif
#if !defined ONE || ONE == 6
	{ KW v = __builtin_offsetof(struct { long a; int b; }, b); sum += v; }
#endif
#if !defined ONE || ONE == 7
	{ KW v = (struct T { int a; } *)0; struct T t = { 2 }; v = &t; sum += v->a; }
#endif
	printf("%ld\n", sum);
	return 0;
}
#endif
