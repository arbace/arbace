/* seg-gs-1225 (doc/core/SPEC.md §15.35): address 0 in a segment, and what stands near it, are as good as any other: the segment's
   base is there. The null pointer is still its number, a test of it is made though the pointer was read through, and no place of
   Rust's is projected from it. __seg_fs beside: musl's thread block begins with its own address. Arbace's own, EPL-1.0. */
/* c2r-text: gs:[{p}] */
/* c2r-text: fs:[{p}] */
/* c2r-mutant: seg-offset */
typedef unsigned long ul;
struct pt { int x; short y; signed char z; struct { int in[2]; }; };
int near(void) { return ((struct pt __seg_gs *) 0)->y; }
int near_in(int i) { return ((struct pt __seg_gs *) 0)->in[i] * 10 + ((struct pt __seg_gs *) 0)->in[1]; }
int null(int __seg_gs *p) { int v = *p; return p ? v : v + 1000; }
int null_part(struct pt __seg_gs *p) { int v = p->z; return p ? v : v + 1000; }
void null_put(struct pt __seg_gs *p, int v) { p->z = v; if (!p) p->x = v + 1; }
ul self(void) { return *(ul __seg_fs *) 0; }
