/* A section walked from its start to its end, entries of which hold an address as a number (doc/core/SPEC.md §15.80): each is an Image in the Rust, of its
   type's size and alignment, among the plain ones. Judged against gcc's object of this file, linked with object-section-image.main.c.
   Arbace's own, EPL-1.0. */
/* c2r-text: static mut second: c2r_rt::Image<c2r_ptrs_mark, mark> */
/* c2r-text: static mut noted: c2r_rt::Image<c2r_ptrs_mark, mark> */
/* c2r-text: static mut fourth: c2r_rt::Image< */
/* c2r-mutant: static-image */
struct mark { unsigned long at; int id; };
struct run { int id; struct { char kind; unsigned long from, to; } in[2]; };
/* (aligned as the kernel writes such an entry: gcc for x86-64 lays a static object of 32 bytes or more at 32, and the walk would meet the gaps) */
#define KEEP(sec) __attribute__((used, section(sec), aligned(8)))
static int far[4] = { 1, 2, 3, 4 };
static struct mark KEEP("marks") first = { 1, 10 };
static struct mark KEEP("marks") second = { (unsigned long)&far[2], 20 };
static struct mark KEEP("marks") third = { 3, 30 };
static struct run KEEP("runs") one = { 1, { { 'a', 2, 3 }, { 'b', 4, 5 } } };
static struct run KEEP("runs") fourth = { 4, { { 'c', 6, 7 }, { 'd', (unsigned long)&far[1], (unsigned long)(far + 4) } } };
static struct run KEEP("runs") nine = { 9, { { 'e', 8, 9 } } };
static struct mark KEEP(".discard.marks") kept = { 7, 70 };
static struct mark KEEP(".discard.marks") noted = { (unsigned long)&far[0], 80 };
int ids(void) { return first.id + second.id + third.id + one.id + fourth.id + nine.id + kept.id + noted.id; }
int *numbers(void) { return far; }
