/* The bytes of a block that is so many times a number, where the number is the first of the two, `rows_of (7, n)` (doc/core/SPEC.md §15.83): what c2r keeps beside the pointer is that product, and rustc
   takes no method of a number that doesn't say its type (E0689), so the whole unit was refused. Beside it the same with the number second, twice a number, a sizeof, an enum, and other methods of a number: less, moved, turned.
   Judged with object-bytes-first.main.c. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-text: 7u64.wrapping_mul( */
/* c2r-mutant: run-bare */
typedef unsigned long size; typedef unsigned int u32; typedef unsigned char u8;
#define ALWAYS static inline __attribute__((__always_inline__))
#define ROOM(p) ((long)__builtin_dynamic_object_size(p, 0))
void *rows_of(size n, size each) __attribute__((__alloc_size__(1, 2), __malloc__)); void *some(size n) __attribute__((__alloc_size__(1), __malloc__));
struct card { int suit; char name[10]; }; enum { PACK = 52 };
ALWAYS void *times(size n, size each) { size all; if (__builtin_mul_overflow(n, each, &all)) return 0; return some(all); }
long week(size n) { char *p = rows_of(7, n); return ROOM(p + 1); }
long turned(size n) { char *p = rows_of(n, 7); return ROOM(p + 1); }
long cards(u32 n) { struct card *p = rows_of(sizeof *p, n); return ROOM(p); }
long packs(u8 n) { struct card *p = rows_of(PACK, n); p++; return ROOM(p); }
long both(size n) { char *p = rows_of(7, 9); p += n; return ROOM(p); }
long either(size n) { char *p; if (n & 1) p = rows_of(3, n); else p = rows_of(n, 5); return ROOM(p); }
long guarded(size n) { char *p = times(6, n); if (!p) return -5; return ROOM(p); }
long below(size n) { char *p = some(100 - n); return ROOM(p); }
long shifted(size n) { char *p = some(1ul << n); return ROOM(p + 2); }
long under(size n) { char *p = some(-(4 - n)); return ROOM(p); }
long hash(u32 n) { return (5u - n) ^ (3u * n) ^ (0x80000001u << n) ^ (~7u >> n) ^ -(9u + n) ^ (11u + n); }
int marks(int n) { return (5 - n) ^ (3 * n) ^ (100 / (n + 1)) ^ -(9 + n) ^ (1 << n) ^ (-64 >> n); }
