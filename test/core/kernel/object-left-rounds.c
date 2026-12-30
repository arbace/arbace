/* kernel-random-2-1226 (doc/core/SPEC.md §15.38): functions refused for one structure's layout are all refused in the first printing, so the
   unit is printed twice, not once more for each of them. Arbace's own, EPL-1.0. */
/* c2r-switch: C2R_LEAVE */
/* c2r-refused: an alignment of 16 inside a packed struct */
/* c2r-rounds: 2 */
/* c2r-left: first second third fourth */
/* c2r-told: ok, in part: 4 of 5 functions stay in C; in C: the static odd: the packed struct's member __anon_0 of a type with an alignment of its own, which Rust takes in no packed type (E0588) */
/* c2r-statics: odd */
/* c2r-mutant: layout-memo */
/* c2r-mutant: part-silent */
struct odd { char a; struct { unsigned b; } __attribute__((aligned(16))); long c; } __attribute__((packed, aligned(8)));
struct odd odd = { 1, 2, 3 };
int first(int n) { return odd.a + n; }
int second(int n) { return odd.b + n; }
int third(int n) { return odd.c + n; }
int fourth(int n) { odd.c = n; return n; }
int fifth(int n) { return n * 2; }
