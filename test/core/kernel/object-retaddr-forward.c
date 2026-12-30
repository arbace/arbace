/* The return address (doc/core/SPEC.md §15.36) of a function that only passes a call on: gcc inlines it from -O2 on wherever its own unit calls it,
   though it has a symbol and other units call that one. There the address is the caller's; through the symbol it is the function's own. A library's
   desk, which notes who asked for a book. Beside it a function of external linkage that does more, which gcc calls. Judged by core-kernel
   c2r-objects-judge against gcc's object of this file, linked with object-retaddr-forward.main.c. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-mutant: ra-forward */
enum desk { FRONT = 1, BACK = 4 };
extern void *lend(long book, long days, enum desk desk, void *who, _Bool late);
extern void remind(int *card, unsigned long size, void *who);
extern long shelf(long);

void *borrow(long book, long days) { return lend(book, days, FRONT, __builtin_return_address(0), 0); }
void *keep_longer(long book) { return lend(book, 90, BACK, __builtin_return_address(0), 1); }
void nudge(int *card) { remind(card, sizeof *card, __builtin_return_address(0)); }

/* each does something after the call, so that no jump stands for it */
void *reader(long book) { void *who = borrow(book, 14); shelf(1); return who; }
void *student(long book) { void *who = shelf(book) > 3 ? borrow(book, 30) : keep_longer(book); shelf(2); return who; }
void letters(int *cards, int n) { for (int i = 0; i < n; i++) nudge(cards + i); shelf(3); }

/* through a function called once, and the address of one of them taken */
static void *member(long book) { void *who = keep_longer(book + 1); shelf(4); return who; }
void *family(long book) { void *who = member(book); shelf(5); return who; }
void *(*const counter)(long, long) = borrow;

/* one that does more: gcc calls it, its address is in its caller */
#define SHELVES n += shelf(n * 3); n ^= shelf(n + 11); n += shelf(n * 5); n ^= shelf(n + 13); n += shelf(n * 7); n ^= shelf(n + 17);
void *search(long n) { SHELVES SHELVES SHELVES SHELVES return lend(n, 7, BACK, __builtin_return_address(0), 0); }
void *visitor(long n) { void *who = search(n); shelf(6); return who; }

/* one that passes nine on, seven of them read from objects: too much for gcc, which calls it */
extern long names, streets, towns, years, fines, loans, seats;
extern void *enrol(long book, long, long, long, long, long, long, long, void *who);
void *form(long book) { return enrol(book, names, streets, towns, years, fines, loans, seats, __builtin_return_address(0)); }
void *newcomer(long book) { void *who = form(book); shelf(7); return who; }
