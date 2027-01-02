/* Our own writing: mirrors.c's other side. */
#include <stdio.h>
typedef unsigned __int128 wide_t; typedef unsigned long half_t;
struct pane { half_t left, right; int smudges; };
wide_t seen(wide_t), seen_in(const wide_t *, int *); half_t foot(wide_t); void wipe(void *, half_t), wipe_pane(struct pane *); int wipe_some(char *, int);
extern const wide_t painted; int measured(wide_t);
static void show(wide_t w) { printf("%lx %lx\n", (half_t) (w >> 64), (half_t) w); }
int main(void)
{
	wide_t face = (wide_t) 0x0102030405060708ul << 64 | 0x090a0b0c0d0e0f10ul; int visitors = 3; char glass[24]; struct pane pane = { 1, 2, 3 };
	show(seen(face)); show(seen(seen(face))); show(seen_in(&face, &visitors)); show(painted);
	printf("%d %lx %d\n", visitors, foot(face), measured(face));
	for (int i = 0; i < 24; i++) glass[i] = i + 1;
	wipe(glass + 3, 0); wipe(glass + 5, 7); wipe_pane(&pane);
	printf("%d %d ", wipe_some(glass + 14, 6), wipe_some(glass, 2));
	for (int i = 0; i < 24; i++) printf("%d ", glass[i]);
	printf("%lu %lu %d\n", pane.left, pane.right, pane.smudges);
	return 0;
}
