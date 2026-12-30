/* kflags-1226 (doc/core/SPEC.md §15.45; doc/core/KERNEL-RUST-RULES.md, T6): a structure of two scalars with padding, assigned. gcc copies its bytes, rustc the two
   scalars, and the padding of the copy holds what stood there: old memory given to a user, a key whose bytes are hashed or compared. The kernel's
   places: a structure cleared by memset and assigned before copy_to_user, nla_put or a hash over sizeof (jhash, rhashtable's keys); memcmp of a copy.
   Arbace's own, EPL-1.0. */
/* c2r-flags: -fno-strict-overflow -fno-strict-aliasing -fno-delete-null-pointer-checks -ftrivial-auto-var-init=zero -fzero-init-padding-bits=all */
/* c2r-text: *a = *c */
/* c2r-mutant: copy-pad */
/* c2r-mutant: pair-empty */
struct key { char c; int i; };
struct ref { void *p; int n; };
struct shorts { char c; short s; };
struct outer { char tag; struct key k; } __attribute__((packed));
struct full { int a, b; };
struct key some[3];
void see(void *p, int n);
void keys(struct key *a, struct key *b) { *a = *b; }
void refs(struct ref *a, struct ref *b) { *a = *b; }
void shorts(struct shorts *a, struct shorts *b) { *a = *b; }
void packed(struct outer *a, struct outer *b) { a->k = b->k; }
void steps(struct key *a, struct key *b) { *a++ = *b++; *a++ = *b++; a->i = b->i; }
void indexed(int i, struct key *b) { some[i] = b[i + 1]; }
int used(struct key *a, struct key *b) { return (*a = *b).i; }
void full(struct full *a, struct full *c) { *a = *c; }
/* a local that is seen: its bytes are the original's */
void local(struct key *b) { struct key k = *b; see(&k, sizeof k); }
void later(struct key *b) { struct key k; k.i = 1; k = *b; see(&k, sizeof k); }
/* (kabi-1226) a pair to rustc though C counts more members: an empty lock, an array without a length */
struct nothing { };
struct tree { union { struct nothing lock; } l; int flags; void *root; };
struct cache { long done; int n; long entry[]; };
void trees(struct tree *a, struct tree *b) { *a = *b; }
void caches(struct cache *a, struct cache *b) { *a = *b; }
