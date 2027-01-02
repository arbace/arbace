/* Beside object-bytes-moved.c. */
typedef unsigned long size;
typedef unsigned int u32;
int printf(const char *, ...);
void *calloc(size, size);
struct pair { long k, v; };
struct shelf { u32 n; struct pair row[8]; char label[6][16]; struct { char mark[4]; char text[12]; } card[5]; long end; };
struct room { struct shelf *left; struct pair own[4]; int at; };
struct annex { struct shelf *shut; };
struct strip { u32 day; u32 mark[40]; char maker[12]; long seal; };
struct shelf hall;
struct strip strip;
size sheets[4][64];
u32 turn;
static int steps;
int step(void) { return steps++ % 3; }
int unbuilt;
void *fetch(size n) { return calloc(n + 256, 1); }
long label_left(int), label_part(struct shelf *, int), letters(struct shelf *, int), cards(struct shelf *, int), sheet(void), kept(struct shelf *, int), kept_next(struct shelf *, int), turns(struct shelf *, int);
long ones(struct shelf *, int), after(int), newest(int), slots(struct shelf *, size), nths(struct shelf *, int), price_room(int), later_price_room(int), weighing_room(int), last_room(int), held(struct room *, int), both(u32, u32);
long unsaid_number(struct shelf *, int), unsaid_step(struct shelf *, int), unsaid_once(int), unsaid_object(struct annex *, int);
void place(struct annex *);
int main(void)
{
	static struct shelf s; static struct room r; static struct annex a;
	place(&a);
	for (int i = 0; i < 5; i++) {
		s.n = i + 2; r.at = i; r.left = &s;
		printf("%ld %ld %ld %ld %ld %ld ", label_left(i), label_part(&s, i), letters(&s, i), cards(&s, i), sheet(), kept(&s, i));
		printf("%ld %ld %ld %ld %ld ", kept_next(&s, i), turns(&s, 6), after(i), newest(i * 9), slots(&s, i * 5));
		printf("%ld %ld %ld %ld ", nths(&s, i), price_room(i * 6), held(&r, i), both(i * 8, 20 - i));
		printf("%ld ", ones(&s, 6 + i));
		printf("%ld %ld %ld ", later_price_room(i * 4), weighing_room(i * 8), last_room(1 + i * 4));
		printf("%ld %ld %ld %ld\n", unsaid_number(&s, i), unsaid_once(i), unsaid_step(&s, i), unsaid_object(&a, i));
	}
	return 0;
}
