/* The return address (doc/core/SPEC.md §15.36) beside a small packed structure whose place c2r does not say: one with a floating member, one aligned over its
   members again: refused by name. Arbace's own, EPL-1.0. */
/* c2r-refused: warm: an argument or a result whose place c2r does not say */
/* c2r-refused: level: an argument or a result whose place c2r does not say */
/* c2r-printed: plain */
/* c2r-mutant: ra-any-member */
struct __attribute__((packed)) heat { int at; float degrees; };
struct __attribute__((packed, aligned(16))) shelf { long a; };
struct __attribute__((packed)) step { short a, b; };
void *plain(struct step s) { return s.a ? __builtin_return_address(0) : 0; }
void *warm(struct heat h) { return h.at ? __builtin_return_address(0) : 0; }
/* 16 bytes, but one register: the second word is no member's */
void *level(struct shelf s, int b) { return s.a == 8 && b == 9 ? __builtin_return_address(0) : 0; }
