/* A store whose element is past the array's end by the time its value's call would come back, which it does not: C computes the address alone, one past the last
   (doc/core/SPEC.md §15.67). The index is bound before the call and used after it. Arbace's own, EPL-1.0. */
/* c2r-mutant: place-early */
int room[3], wide[2][3];
extern int leave(int);
/* the one index without an element is asked last, and its call ends the program */
int put(int at)
{
	room[at] = leave(at);
	return room[at] - at;
}
int moved(int i)
{
	int own[4] = { 1, 2, 3, 4 };
	own[i++] = leave(7);
	own[i] += leave(0) + 20;
	wide[1][i] = leave(1);
	return own[0] + 10 * own[1] + 100 * own[2] + 1000 * wide[1][2] + 10000 * i;
}
