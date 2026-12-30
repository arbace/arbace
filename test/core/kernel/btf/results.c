/* Where a function's result goes (orc-cures-1228; doc/core/BTF.md, 4.2): in registers, and its first parameter is in RDI, or in memory whose address RDI has, and each
   parameter is a register further on. gcc's answer is in the code it makes, pahole's in what it leaves out; one question a function. */

/* a long that is not at a long's place, in 9 bytes: memory */
struct __attribute__((packed)) late { char tag; long value; };
struct late result_late(int first) { struct late r = { 1, first }; return r; }

/* the same in 8 bytes: memory too, the size doesn't matter */
struct __attribute__((packed)) beside { char tag; int value; short more; char last; };
struct beside result_beside(int first) { struct beside r = { 1, first }; return r; }

/* more than 16 bytes: memory */
struct wide { long a, b, c; };
struct wide result_long(int first) { struct wide r = { first }; return r; }

/* a long double over an int: memory; one alone: the processor's stack of them */
union shared { long double real; int whole; };
union shared result_shared(int first) { union shared r; r.whole = first; return r; }
struct alone { long double real; };
struct alone result_alone(int first) { struct alone r = { first }; return r; }

/* packed, and each field at a place its type may have: registers */
struct __attribute__((packed)) even { int value; short more; };
struct even result_even(int first) { struct even r = { first }; return r; }
struct __attribute__((packed)) bytes { char tag; char rest[8]; };
struct bytes result_bytes(int first) { struct bytes r = { first }; return r; }
struct __attribute__((packed)) low { char tag; int value; };
struct shifted { char lead[3]; struct low in; };
struct shifted result_shifted(int first) { struct shifted r = { { 1 }, { 2, first } }; return r; }

/* bit-fields across the bytes: registers */
struct __attribute__((packed)) bits { char tag; int low : 17; int high : 20; };
struct bits result_bits(int first) { struct bits r = { 1, first }; return r; }

/* two per-CPU variables of functions, which pahole doesn't write, beside one of the file's */
static __attribute__((section(".data..percpu"))) int plain;
int counts(void)
{
	static __attribute__((section(".data..percpu"))) long hidden;
	{
		static __attribute__((section(".data..percpu"))) char deep;
		deep++;
	}
	return ++plain + ++hidden;
}
