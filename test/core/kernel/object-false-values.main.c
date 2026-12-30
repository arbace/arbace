extern int printf(const char *, ...);
extern int choose(int), elvis(int), pick(int), operand(int), result(int), initial(int), passed(int), stored(int *, int), stated(int);
extern _Bool truth(int);
extern void test(int), turned(int);
static int steps;
int asked(int n) { printf("asked %d\n", n); return n; }
void step(int n) { if (++steps > 100) __builtin_trap(); printf("step %d\n", n); }
int main(void)
{
	int p[2] = { 9, 9 };
	printf("%d\n", choose(20)); printf("%d\n", elvis(20)); test(20); printf("%d\n", pick(20)); printf("%d\n", operand(20));
	printf("%d %d\n", result(20), truth(20)); printf("%d\n", initial(20)); printf("%d\n", passed(20));
	printf("%d\n", stored(p, 20)); printf("%d %d\n", p[0], p[1]); printf("%d\n", stated(20)); turned(20);
	return 0;
}
