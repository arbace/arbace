#define A(n) int *p##n
#define B(n) A(n##0), A(n##1), A(n##2), A(n##3), A(n##4), A(n##5), A(n##6), A(n##7)
#define C(n) B(n##0), B(n##1), B(n##2), B(n##3), B(n##4), B(n##5), B(n##6), B(n##7)
#define D C(1), C(2)
void foo (D) __attribute__((nonnull (	// the bytes of d.bin, 65 to 68: parameters
#embed "d.bin"
)));
[[gnu::nonnull (
#embed "d.bin" limit (2)
)]] void bar (D);
void baz (D) __attribute__((nonnull (1,
#embed "d.bin" limit (1)
, 2)));
