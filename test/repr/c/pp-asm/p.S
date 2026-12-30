#define S3(a) a##2-x
#define S4(a) .##a.b
#define S5(a) a##2.b
#define S6(a,b) a##b+c
#define S7(a) -##a-c
#define S8(a) a##a##a-c
#define S9(a) x a##-3
#define T1(a) a##.b
#define T2(a) .##a
#define T3(a) .##a##b
#define T4(a,b) a##b/c
#define T5(a) $##a.
#define T6(a) %##a##x
S3(1) S3(q) S3()
S4(+) S4(.) S4(r)
S5(1) S5(.)
S6(1,2) S6(+,3) S6(1,+) S6(,) S6(+,)
S7(-) S7(1) S7(x) S7()
S8(1) S8(-) S8(.) S8(q)
S9(4) S9(.) S9(-) S9(>)
T1(.) T1(1) T1(q) T1(-)
T2(.x) T2(1) T2(x) T2(+) T2(.)
T3(.) T3(1) T3(x) T3(+)
T4(/,) T4(/,/) T4(1,) T4(<,<)
T5(1) T5(.) T5(a)
T6(:) T6(r) T6(%)
#define V1(f,x...) f,##x.c
#define T7(a) a##+.b
#define T8(a,b) a##b.c
#define T9(a) [a##:]a##%>
S6(,3) S6(,+) S6(,-) S6(3,) 
V1(a,1) V1(a,.) V1(a) V1(a,) V1(a,b,1)
T7(1) T7(+) T7() T7(.)
T8(.,.) T8(1,.) T8(,.) T8(.,)
T9(%) T9(<) T9(:)
