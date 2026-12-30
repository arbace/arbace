/* kflags-1226 (doc/core/SPEC.md §15.68): a structure or union of 2, 4 or 8 bytes stored whole through a pointer to volatile, its value as it came, read from
   another object, or made of its parts: one store in the machine code at every level, as gcc's; of 6 or 12 bytes in two pieces. rustc stores a scalar at once and
   copies what lies in memory, which LLVM may split at opt-level 2: volatile-wrapped, a piece moved as the packed structure it was read as, 12 bytes in three. Arbace's own, EPL-1.0. */
/* c2r-flags: -ftrivial-auto-var-init=zero -fzero-init-padding-bits=all */
/* c2r-mutant: volatile-wrapped */
/* c2r-mutant: volatile-whole */
/* c2r-told: ok, whole */
/* c2r-opt: s */
/* c2r-opt: 3 */
/* c2r-one-access: given_twins movq */
/* c2r-one-access: loaded_twins movq */
/* c2r-one-access: given_mixed movq */
/* c2r-one-access: loaded_mixed movq */
/* c2r-one-access: given_nested movq */
/* c2r-one-access: loaded_nested movq */
/* c2r-one-access: given_halves movl */
/* c2r-one-access: loaded_halves movl */
/* c2r-one-access: given_bytes movw */
/* c2r-one-access: loaded_bytes movw */
/* c2r-one-access: given_either movq */
/* c2r-one-access: loaded_either movq */
/* c2r-one-access: given_small movw */
/* c2r-one-access: loaded_small movw */
/* the pieces of 12 and of 6 bytes, a value made of parts the one that came apart */
/* c2r-accesses: made_three movq movl */
/* c2r-accesses: made_six movl movw */
/* c2r-accesses: given_three movq movl */
/* c2r-accesses: loaded_three movq movl */
/* c2r-one-access: made_twins movq */
/* c2r-one-access: made_nested movq */
/* c2r-one-access: made_halves movl */
/* c2r-one-access: made_bytes movw */
/* c2r-one-access: right_of movq */
/* c2r-one-access: swapped movq */
struct twins { unsigned left, right; };
struct mixed { int wide; short narrow; };
struct nested { struct twins only; };
struct halves { unsigned short left, right; };
struct bytes { unsigned char left, right; };
struct three { unsigned x, y, z; };
struct six { unsigned short x, y, z; };
union either { unsigned char tag; struct twins both; };
union small { unsigned short word; struct bytes both; };
/* a value as it comes, in a register, and one read from another object */
#define STORES(K, T) void given_##T(volatile K T *at, K T v) { *at = v; } void loaded_##T(volatile K T *at, const K T *from) { *at = *from; }
STORES(struct, twins) STORES(struct, mixed) STORES(struct, nested) STORES(struct, halves) STORES(struct, bytes) STORES(struct, three) STORES(union, either) STORES(union, small)
/* one made of its parts (a nested one without a local gcc stores member by member) */
void made_twins(struct twins *at, unsigned x) { *(volatile struct twins *) at = (struct twins) { x, x }; }
void made_nested(volatile struct nested *at, unsigned x, unsigned y) { struct nested v = { { x, y } }; *at = v; }
void made_halves(volatile struct halves *at, unsigned x) { *at = (struct halves) { x, x + 1 }; }
void made_bytes(volatile struct bytes *at, unsigned x) { *at = (struct bytes) { x, x + 1 }; }
void made_three(volatile struct three *at, unsigned x) { *at = (struct three) { x, x, x }; }
void made_six(volatile struct six *at, unsigned x) { *at = (struct six) { x, x, x }; }
/* a union with a value in its smallest member alone */
void tagged(volatile union either *at, unsigned char tag) { union either v; v.tag = tag; *at = v; }
/* a whole read whose value is taken apart at once: of the half alone the read stays whole */
unsigned right_of(const volatile struct twins *at) { struct twins v = *at; return v.right; }
unsigned swapped(const volatile struct twins *at) { struct twins v = *at; return v.right - v.left; }
