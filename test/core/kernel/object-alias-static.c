/* A static c2r writes no Rust for, its C in the shim (doc/core/SPEC.md §15.39), that has a second name (§15.52): the shim makes the name
   too, beside the object, and the Rust reads and writes the one object by either. (An address as a number has no Rust form in a vector; in a
   plain member it has one, §15.80.) Judged against gcc's object of this file, linked with object-alias-static.main.c. Arbace's own, EPL-1.0. */
/* c2r-statics: by_name shared table */
/* c2r-told: ok, all functions in Rust; in C: 3 statics by_name, shared, table: its address held as a number where c2r has no form of it, in a vector */
/* c2r-mutant: shim-alias */
/* c2r-mutant: alias-nowhere */
/* c2r-mutant: static-alone */
/* c2r-local: table_own table */
#define A(...) __attribute__((__VA_ARGS__))
static int counts[4] = { 1, 2, 3, 4 };
typedef unsigned long pair __attribute__((vector_size(16)));
struct entry { pair at; int size; };
/* an address held as a number in a vector, a member: no Rust static's */
static struct entry table[2] = { { { (unsigned long)&counts[1], 1 }, 4 }, { { (unsigned long)&counts[3], 1 }, 8 } };
extern struct entry table_too[2] A(unused, alias("table"));
extern struct entry table_three[2] A(weak, alias("table_too"));
/* one more of internal linkage, the shim's as its target is */
static typeof(table) table_own A(used, alias("table"));
struct entry shared = { { (unsigned long)&counts[2], 1 }, 16 };
extern struct entry shared_too A(alias("shared"));
/* the Rust's, an alias of its own beside them */
static int plain = 5;
extern int plain_too A(alias("plain"));
/* the shim's, holding the address of that alias, which is another unit's to it */
static struct entry by_name = { { (unsigned long)&plain_too, 1 }, 7 };

int sizes(void) { return table[0].size * 1000 + table_too[1].size * 100 + shared.size + shared_too.size + plain; }
int at(int i) { return *(int *)table_too[i].at[0] * 10 + *(int *)shared_too.at[0]; }
void grow(int i) { table[i].size += 1; table_too[i].size += 1; shared.size += 2; shared_too.size += 2; plain += 1; }
int same(void) { return (&table[1] == &table_too[1]) + 2 * (&shared == &shared_too); }
int named(void) { return *(int *)by_name.at[0] * 10 + by_name.size; }
