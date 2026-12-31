/* The size of an object asked before the text says it (doc/core/SPEC.md §15.83). A larder: `jars` is declared with `[]`, asked for, and given its jars further down, and gcc 15.2 has 20 bytes for the plain question of `jam`, not the dynamic one alone, and 16 from the second jar on in `honey`; c2r has no number and says so of both, as of `syrup`, who asks
   the dynamic one. `crumbs` stand in another unit, gcc has no size either, and nothing is said of `bread`. `count` asks when the jars are there. The mutant tells of the dynamic question alone. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -w */
/* c2r-printed: bread count honey jam syrup */
/* c2r-lost: honey jam syrup */
/* c2r-says: ok, whole but for 3 sizes that gcc may know and c2r doesn't, in jam, honey, syrup: a check that goes by one isn't made there */
/* c2r-mutant: os-lost-plain */
int weigh(const void *, unsigned long);
static int jars[];
extern int crumbs[];
int jam(void) { return weigh(jars, __builtin_object_size(jars, 0)); }
int honey(int shelf) { return weigh(&jars[shelf], __builtin_object_size(&jars[1], 0)); }
int syrup(void) { return weigh(jars, __builtin_dynamic_object_size(jars, 0)); }
int bread(void) { return weigh(crumbs, __builtin_object_size(crumbs, 0)); }
static int jars[] = { 3, 1, 4, 1, 5 };
int count(void) { return weigh(jars, __builtin_object_size(jars, 0)); }
