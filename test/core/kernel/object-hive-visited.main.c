// The C beside object-hive-visited.c: a yard of six hives, whose count says four.
#include <stdio.h>
#include <stdlib.h>

struct queen { short born; unsigned char dots[14]; };
struct hive { int bees; int frames; struct queen queen; long honey; char lid[12]; };
struct yard { const char *where; int hives; struct hive hive[]; };
struct frame { int cells; char wax[20]; long weight; };

void lid_there(struct yard *y, int i);
void lid_kept(struct yard *y, int i);
void queen_there(struct yard *y, int i);
void hive_there(struct yard *y, int i);
void lid_of_either(struct yard *y, int i, int j);
void lid_after_smoke(struct yard *y, int i);
void hive_after_smoke(struct yard *y, int i);
void every_lid(struct yard *y, int n);
void wax_there(int n);
void two_waxes(int n);
void lid_asked(struct yard *y, int i);
void frame_after(int n);
void frame_when(int n);
void frame_round(int n);
void wax_back(int n);

void read_out(const char *what, long all, long part) { printf("%s: %ld, %ld\n", what, all, part); }
void covers(const char *what, unsigned long all, unsigned long there) { printf("%s: %s\n", what, all >= there ? "enough" : "too few"); }
void visit(int hive) { printf("visit %d\n", hive); }
struct frame *frames_from_store(int cold, unsigned long bytes)
{
	static long store[256];
	printf("%lu bytes from the store%s\n", bytes, cold ? ", cold" : "");
	return (struct frame *)store;
}

int main(void)
{
	struct yard *y = calloc(1, sizeof *y + 6 * sizeof(struct hive));
	y->where = "behind the mill";
	y->hives = 4;
	for (int i = 0; i < 5; i++) {
		lid_there(y, i);
		lid_kept(y, i);
		queen_there(y, i);
		hive_there(y, i);
		lid_of_either(y, i, 2);
		lid_after_smoke(y, i);
		hive_after_smoke(y, i);
		lid_asked(y, i);
	}
	every_lid(y, 5);
	y->hives = 2;
	every_lid(y, 3);
	for (int n = 1; n < 5; n++) {
		wax_there(n);
		two_waxes(n);
		frame_after(n);
		frame_when(n);
		frame_round(n);
		wax_back(n);
	}
	free(y);
	return 0;
}
