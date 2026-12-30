/* kflags-1226 (doc/core/SPEC.md §15.33): a member or an element initialized from a whole value, in an object the kernel's options begin as zero
   (-ftrivial-auto-var-init=zero -fzero-init-padding-bits=all): `struct msg m = { .at = *p, .n = 1 }`, an event with a time or a key in it that copy_to_user,
   nla_put or a hash takes by its bytes. Rust writes the member's scalars alone, so its padding held what the frame did before: gcc leaves the source's
   padding or zero there. see gives the bytes of an object it is handed the address of; the harness fills the stack first.
   Arbace's own, EPL-1.0. */
/* c2r-flags: -fno-strict-overflow -fno-strict-aliasing -fno-delete-null-pointer-checks -ftrivial-auto-var-init=zero -fzero-init-padding-bits=all */
/* c2r-mutant: member-pad */
struct pair { char c; int i; };
struct key { char c; int i; short s; };
struct late { char kind; union { struct { int id; long until; } a; long x[2]; } u; };
struct hold { struct pair p; long z; };
struct holdk { struct key k; char e; };
struct deep { char a; struct hold h[2]; };
struct holdl { struct late l; int n; };
void see(const void *p, unsigned long n);
struct pair made(int i);
struct key madek(int i);
void read_member(struct pair *q) { struct hold v = { .p = *q, .z = 1 }; see(&v, sizeof v); }
void called_member(int i) { struct hold v = { .z = 1, .p = made(i) }; see(&v, sizeof v); }
void element(struct pair *q, int i) { struct pair v[3] = { *q, { 1, 2 }, made(i) }; see(v, sizeof v); }
void whole_kept(struct key *q) { struct holdk v = { .k = *q, .e = 1 }; see(&v, sizeof v); }
void whole_called(int i) { struct holdk v = { .k = madek(i), .e = 1 }; see(&v, sizeof v); }
void two_deep(struct pair *q, struct hold *h) { struct deep v = { .a = 1, .h = { { .p = *q, .z = 2 }, *h } }; see(&v, sizeof v); }
void with_union(struct late *q) { struct holdl v = { .l = *q, .n = 3 }; see(&v, sizeof v); }
void either(struct pair *q, int k) { struct hold v = { .p = k ? *q : (struct pair){ 4, 5 }, .z = 1 }; see(&v, sizeof v); }
void unseen(struct pair *q, int k) { struct pair t = *q; t.i += k; { struct hold v = { .p = t, .z = 1 }; see(&v, sizeof v); } }
void literal(struct pair *q) { see(&(struct hold){ .p = *q, .z = 6 }, sizeof(struct hold)); }
void again(struct pair *q, int n) { while (n--) { struct hold v = { .p = *q, .z = n }; see(&v, sizeof v); } }
/* the same, where an asm statement reads the object: no address is taken in the C */
long by_asm(struct pair *q) { struct hold v = { .p = *q, .z = 1 }; long r; asm("movq %1, %0" : "=r"(r) : "m"(v)); return r; }
/* an object asked not to begin as zero, one a switch's head declares: what is stored there alone is read */
void asked(int k) { __attribute__((uninitialized)) struct pair v[4]; for (int i = 0; i < 4; i++) { v[i].c = k; v[i].i = i; see(&v[i].i, sizeof(int)); } }
void head(int k) { switch (k) { struct pair v; case 1: v.c = 2; v.i = k; see(&v.i, sizeof v.i); break; default: v.i = 7; see(&v.i, sizeof v.i); } }
