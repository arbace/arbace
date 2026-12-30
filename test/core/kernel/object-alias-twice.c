/* An object the Rust holds that the C shim's text names in two ways (doc/core/SPEC.md §15.52): there each is another unit's symbol, which gcc
   takes for two objects, so that a store by one name is not seen by a read of the other: refused by name. Printed, the harness reads the
   old value. Judged by core-kernel c2r-objects-judge against gcc's object of this file, linked with object-alias-twice.main.c. Arbace's own, EPL-1.0. */
/* c2r-refused: the object level, which the C shim names in two ways, level and level_too */
/* c2r-mutant: alias-shim-two */
int level = 1;
extern int level_too __attribute__((alias("level")));
/* the shim's, for its x87 statement */
int negated(double d)
{
	level = 2;
	level_too = 3;
	__asm__("fchs" : "+t"(d));
	return (int)d + level;
}
