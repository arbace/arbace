/* What gcc gives an effect that no node of a function shows, a structure's scalars in the other byte order here (doc/core/SPEC.md §15.53):
   ci's builder refuses the unit by the checker's note, an object was printed without a word. Judged by core-kernel c2r-objects-judge
   against gcc's object of this file, linked with object-byte-order.main.c. Arbace's own, EPL-1.0. */
/* c2r-refused: the attribute scalar_storage_order, which c2r does not print */
/* c2r-mutant: noted */
struct __attribute__((scalar_storage_order("big-endian"))) wire { int length; short kind; };
int length_of(const struct wire *w) { return w->length; }
void set_kind(struct wire *w, int k) { w->kind = k; }
