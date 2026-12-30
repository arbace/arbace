/* K3 (doc/core/SPEC.md §15.3's dispatch tier): a case inside an if of its switch, the switch itself inside an if, a loop, another switch's
   arm. Judged by core-kernel c2r-objects-judge against gcc's object of this file, linked with object-case-nested.main.c. Arbace's own,
   EPL-1.0. */
/* c2r-mutant: case-within */
int in_if(int n, int r)
{
	if (n > r) {
		switch (n - r) {
		case 1: r = 4; break;
		case 2: if (r & 1) { r += 30;
		case 3: r *= 2; } else r--;
			n++;
			break;
		default: return -n;
		}
		r += n * 100;
	}
	return r;
}
int in_loop(int n)
{
	int sum = 0;
	for (int i = 0; i < n; i++) {
		if (i == 7) continue;
		switch (i & 3) {
		case 0: sum += 1; break;
		case 1: if (sum & 1) { sum += 10;
		case 2: sum += 100; }
			break;
		default: if (i > 9) break; sum *= 2;
		}
		if (sum > 5000) break;
	}
	return sum;
}
int in_switch(int a, int b)
{
	int r = 0;
	switch (a) {
	case 1:
		switch (b) {
		case 1: r = 1; break;
		case 2: while (r < 5) { r += 2;
		case 3: r++; }
		}
		r += 50;
	case 2: r += 1000; break;
	default: r = -1;
	}
	return r;
}
