/* K3-S7's road to the boot (doc/core/SPEC.md §15.20): a unit compiled -fPIC, as the kernel's startup code is, which runs before the
   kernel's own mapping: no panic, whose location is an absolute address and whose handler is elsewhere, but the instruction
   gcc's trap is; and no shim function of a call rustc proves dead, whose operand names a symbol no part of the program has; a call through a pointer that
   may be null no panic of core's either; an alias of an object.
   Judged by core-kernel c2r-objects-judge against gcc's object of this file, linked with object-pic.main.c.
   Arbace's own, EPL-1.0. */
/* c2r-flags: -fPIC */
/* c2r-text: asm!("ud2" */
/* c2r-no-undef: absent */
/* c2r-no-text: .unwrap() */
/* c2r-mutant: pic-panic */
/* c2r-mutant: pic-call */
/* c2r-mutant: shim-entries */
/* c2r-mutant: alias-object */
extern __attribute__((__visibility__("hidden"))) char absent[];
/* the second byte of an object; the operand is a parameter changed before, so the statement is the shim's, a function a call */
static inline __attribute__((__always_inline__)) int second_of(const void *name) {
  int v;
  name++;
  asm("movsbl %c1(%%rip), %0" : "=r" (v) : "i" (name));
  return v;
}
static inline unsigned long mask(void) { return 0; }
unsigned slot(unsigned v, unsigned per) { return v / per + v % per; }
int plain(int v) {
  if (mask()) v += second_of(absent);
  return v + 1;
}
int levels = 4;
extern int __near_levels __attribute__((__alias__("levels")));
int deeper(void) { return ++levels; }
int through(int (*f)(int), int v) { return f(v) + 1; }
