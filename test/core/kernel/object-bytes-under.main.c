/* Beside object-bytes-under.c. */
typedef unsigned long size;
int printf(const char *, ...);
void *calloc(size, size);
struct piano { short pedals[4]; char keys[88]; int here; long tuned; };
static struct piano upright;
void *built(size n) { static long room[64]; return room; }
void look(void *p) { (void)p; }
long from_key(struct piano *, int), from_first(struct piano *, long), from_here(struct piano *), moved(struct piano *, int), moved_twice(struct piano *, int, int), known_piano(int), known_first(int), built_piano(size, int);
struct song { int notes; char at[20]; } tune = { 20 };
long from_note(struct song *, int), two_before(struct song *), handed(struct piano *, int, int);
long lower_by_four(struct piano *), walked_down(struct piano *, int), walked_up(struct piano *, int);
int main(void)
{
	static const int downs[] = { 0, 5, 87, 88, 90, -1, -4, -8, -9, -2000000000 };
	struct piano *p = &upright;
	for (int i = 0; i < 10; i++) {
		int d = downs[i];
		p->here = d;
		printf("%d: %ld %ld %ld %ld %ld %ld %ld\n", d, from_key(p, d), from_first(p, d), from_here(p), moved(p, d), known_piano(d), known_first(d), built_piano(100, d));
	}
	printf("%ld %ld\n", moved_twice(p, 4, 6), moved_twice(p, 4, -3)); /* (in front of the keys: object-bytes-returned.c) */
	printf("%ld %ld %ld %ld\n", lower_by_four(p), walked_down(p, 0), walked_up(p, 0), walked_up(p, 30));
	printf("%ld %ld %ld %ld\n", from_note(&tune, 3), from_note(&tune, -1), from_note(&tune, -2000), two_before(&tune));
	printf("%ld\n", handed(p, 4, 6));
	return 0;
}
