/* What a typedef's type says besides its kind (doc/core/SPEC.md §15.60): the alignment it lowers, so an access through a pointer to it stands at
   any address (§15.20), and its const, so nothing writes the object by any of its names (§15.52). The typedef's name stood around the type, and
   neither was seen: a plain access of an address that is not aligned, which Rust leaves undefined. Judged by core-kernel c2r-objects-judge
   against gcc's object of this file, linked with object-typedef-marks.main.c. Arbace's own, EPL-1.0. */
/* c2r-text: pub extern "C" fn sum() */
/* c2r-text: (*(p as *const c2r_rt::Unaligned<i32>)).0 */
/* c2r-text: (*(p as *mut c2r_rt::Unaligned<i64>)).0 = v */
/* c2r-mutant: type-names */
/* c2r-mutant: una-plain */
#define A(...) __attribute__((__VA_ARGS__))
typedef int any_int A(aligned(1));
typedef long low_long A(aligned(2));
int get(any_int *p) { return *p; }
void put(low_long *p, long v) { *p = v; }
typedef const unsigned short word_t;
typedef struct { unsigned char at, by; } step_t;
typedef const step_t fixed_t;
static word_t words[] A(section(".rodata.words")) = { 1, 2, 3 };
extern word_t word_table[3] A(alias("words"));
static fixed_t steps[2] A(section(".rodata.steps")) = { { 1, 2 }, { 3, 4 } };
extern fixed_t step_table[2] A(alias("steps"));
unsigned sum(void) { unsigned s = 0; for (int i = 0; i < 2; i++) s += words[i] + steps[i].at * steps[i].by; return s; }
