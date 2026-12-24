/* c-names-1224, silent-left-1224: _Atomic the qualifier and _Atomic(T) the specifier, each read and printed as it stands: the qualifier before a
   typedef of a const type was printed _Atomic(CI), and in the brackets of an array parameter atomic. */
typedef const int CI; typedef int A3[3]; typedef int *IP;
int *_Atomic p; int *const _Atomic q = 0; _Atomic IP r; _Atomic(IP) s; _Atomic(int *) *t; int *_Atomic *u;
_Atomic(int) a[3]; _Atomic(int (*)(int)) f; int (*_Atomic g)(int); struct S { _Atomic unsigned x; _Atomic(long) y; } sv;
_Atomic volatile CI d = 1; volatile _Atomic(int) e; static _Atomic int h; int k;
int fn(_Atomic int a, int b[static 3], _Atomic(int) c) { typeof(_Atomic int) z = a; return sizeof(_Atomic(int)) + _Alignof(_Atomic long) + (int)(_Atomic int)z + _Generic(&a, _Atomic int *: 1, _Atomic(int) const *: 2); }
int q(int a, int b[static _Atomic 3], int c[const restrict], int d[_Atomic volatile a]) { return b[0] + c[0] + d[0]; }
void g(int [static _Atomic const 2], int *_Atomic const);
