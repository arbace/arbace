/* ci-run verdict: exit 0. A nested function (GNU C) that returns a structure of variable size, the size a local's of the function around it: every byte
   arrives, whatever returns it, through a pointer and two functions deep too; and the sizes of the function around are read within, a structure's, an
   array's, a pointer's rows and a typedef's. ci's results were all zeros, without a word. Many of them in a
   loop don't fill the stack. Checks itself. */
#include <stdio.h>

static int bad;
static void want(const char *what, int got, int is) { if (got != is) { printf("%s: %d, not %d\n", what, got, is); bad = 1; } }

static void results(int n)
{
	typedef struct { int first; char body[n]; int last; } Parcel;
	Parcel sent, got, spare;
	int asked = 0;
	void fill(Parcel *p, int with) { p->first = with; for (int i = 0; i < n; i++) p->body[i] = with + i; p->last = with + n; }
	int right(Parcel *p, int with) {
		int ok = p->first == with && p->last == with + n;
		for (int i = 0; i < n; i++) ok &= p->body[i] == with + i;
		return ok;
	}
	Parcel plain(void) { asked++; return sent; }
	Parcel through(Parcel *p) { return *(Parcel *)p; }
	Parcel local(int with) { Parcel made; fill(&made, with); return made; }
	Parcel either(int which) { if (which) return sent; Parcel other; fill(&other, 60); return other; }
	Parcel deeper(void) { Parcel inner(void) { Parcel made; fill(&made, 40); made.last = sent.last; return made; } spare = inner(); return spare; }

	fill(&sent, 1), fill(&got, 100);
	got = plain();
	want("a result", right(&got, 1), 1);
	got = through(&got);
	want("by a pointer", right(&got, 1), 1);
	got = local(20);
	want("a local's", right(&got, 20), 1);
	got = either(0);
	want("the second return", right(&got, 60), 1);
	got = either(1);
	want("the first return", right(&got, 1), 1);
	got = deeper();
	want("two deep", got.first == 40 && got.body[n - 1] == 40 + n - 1 && got.last == 1 + n, 1);
	Parcel (*by)(int) = local;
	got = by(30);
	want("called by a pointer", right(&got, 30), 1);
	want("a member of a result", plain().last, 1 + n);
	want("each called once", asked, 2);
}

/* a result's room is given back after its statement, alloca's in the same one is not */
static int many(int n)
{
	typedef struct { char body[n]; } Bag;
	Bag one, two;
	int sum = 0;
	char *kept[3];
	Bag of(int with) { Bag made; for (int i = 0; i < n; i++) made.body[i] = with; return made; }
	for (int i = 0; i < 30000; i++) { one = of(i % 7); sum += one.body[n - 1]; }
	for (int i = 0; i < 30000; two = of(2), i++) if (i) sum += two.body[0];
	for (int i = 0; i < 3; i++) { one = of(5), kept[i] = __builtin_alloca(8), kept[i][0] = kept[i][7] = i + 1; two = of(6); }
	for (int i = 0; i < 3; i++) if (kept[i][0] != i + 1 || kept[i][7] != i + 1) return -1;
	return sum + one.body[1] + two.body[1];
}

static int sizes(int n)
{
	typedef short Row[n];
	Row rows[3];
	short (*at)[n] = rows;
	struct mixed { char head[n]; long tail; } m;
	int inside(int i) {
		Row own;
		own[n - 1] = 3;
		m.tail = 4;
		at[i][n - 1] = 50;
		return sizeof(Row) == n * 2 && sizeof rows == n * 6 && sizeof own == sizeof *at && (char *)(at + 1) - (char *)at == n * 2
		       ? rows[i][n - 1] + own[n - 1] + (int)m.tail : -1;
	}
	return inside(2);
}

int main(void)
{
	results(10);
	results(3);
	results(33);
	want("many results", many(400), 149993 + 11);
	want("sizes read within", sizes(7), 57);
	return bad;
}
