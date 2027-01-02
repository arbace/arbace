/* A size asked of an argument that does something, a call's result: gcc 15.2 has worked it out once and knows the block's bytes, in a function that it inlines. c2r tells a number of them and those of an object that the function's address is in (since 2026-12-28), and since lost-call-0102 an allocated block's (doc/core/SPEC.md §15.83); not one that an inline function gives back through a cast of `c ? p : q`, `from_typed_call`, and says so: the c2r-lost line.
   Here a week is taken out of a calendar, a row of days for each month, or out of a block. Where the argument stands in the builtin itself, gcc says the unknown. Judged with object-bytes-does.main.c. Arbace's own. */
/* c2r-lost: from_typed_call */
/* c2r-told: ok, whole but for 1 size that gcc may know and c2r doesn't, in from_typed_call: a check that goes by one isn't made there */
/* c2r-mutant: os-does */
/* c2r-mutant: lost-nameless */
/* c2r-mutant: os-lost-arms */
typedef unsigned long size;
#define ALWAYS static inline __attribute__((__always_inline__))
struct week { short day[7]; };
extern const short calendar[12][31];
extern unsigned days_wanted;
void *fetch(size n) __attribute__((malloc, alloc_size(1)));
void copied(struct week *to, const struct week *from, size n);
void year_ends(size left, size n);

/* (a pointer to days alone, by its type; the arm not taken is the compiler's to refuse) */
#define DAYS(p) _Generic((p), const short *: (p), short *: (p))
ALWAYS const struct week *week_of(unsigned month, unsigned day) { const short *first = calendar[month % 12]; first += day; return (const struct week *)first; }
/* (the year's last days, so many of them) */
ALWAYS const struct week *last_days(unsigned many) { const short *after = &calendar[11][31]; return (const struct week *)(after - many); }
ALWAYS const struct week *typed_block(size n) { const short *first = fetch(n); return (const struct week *)(1 ? DAYS(first) : (const short *)(sizeof *first * n)); }
ALWAYS void take(struct week *to, const struct week *from, size n)
{
	const size left = __builtin_dynamic_object_size(from, 0);
	if (left != -1ul && left < n) { year_ends(left, n); n = left; }
	copied(to, from, n);
}

void from_call(struct week *to, size n) { take(to, fetch(n), 14); }
void from_typed_call(struct week *to, size n) { take(to, typed_block(n), 14); }
void from_number(struct week *to) { take(to, fetch(40), 14); }
void from_month(struct week *to, unsigned month, unsigned day) { take(to, week_of(month, day), 2 * days_wanted); }
void from_year_end(struct week *to, unsigned many) { take(to, last_days(many), 2 * days_wanted); }
long in_builtin(size n) { return (long)__builtin_dynamic_object_size(fetch(n), 0); }
