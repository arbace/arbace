/* Memory of a length known only at run time, asked within the condition of an `if` or within another expression, and with a length masked by a bitwise and, which is no address of the local (doc/core/SPEC.md §15.71): in the condition it is asked once, before
   either arm, and stands until the function returns. A diver who asks for the depth of the day before saying whether to dive. Written from that idea alone, judged with object-stack-down-asked.main.c, against gcc 15.2's object. Arbace's own. */
/* c2r-mutant: down-and */
typedef unsigned long size;
extern void sank(int who); extern int tide(int); extern void told(const char *, long);
extern unsigned int depth_of_day;
/* the day's depth, by an output of assembly, in memory and in a register */
#define DAY(to) __asm__ __volatile__("movl %1, %0" : "=r"(to) : "m"(depth_of_day))
/* The diver breathes out along a hose as long as the day is deep, and an arm looks at its far end again after the call. */
int dived(int who, int fit)
{
	unsigned char *hose;
	unsigned int metres;

	if (({
		    unsigned int day;
		    int air = fit;

		    DAY(day);
		    metres = day & 0x1a6;
		    hose = __builtin_alloca(metres);
		    for (unsigned int m = 0; m < metres; m++)
			    hose[m] = (unsigned char)(who + 3 * m);
		    if (metres)
			    air -= hose[metres / 2];
		    air;
	    }) > 20) {
		sank(who);
		return metres ? 1000 + hose[metres - 1] : 1000;
	}
	sank(-who);
	return metres ? -(int)hose[0] : -1000;
}
/* the condition turned round, compared and joined to another that is asked after it; a value in the arms */
long asked_first(int who, int more) {
  long r = 5;
  if (!({ int feet = who * 8; char *line = __builtin_alloca(feet); line[feet - 1] = 7; sank(1); line[feet - 1] - tide(0); }) || more > 3) r += 10;
  else if (more) r += 20;
  sank(2);
  return r * 2;
}
/* a value kept, one block in the other, with something said before and after */
int kept(int who) {
  int before = tide(1);
  int got = ({ int n = who + before; ({ char *bell = __builtin_alloca(n); bell[0] = n; sank(3); bell[0]; }) + 1; });
  told("kept", got);
  return got * 10 + before;
}
/* the length by assembly and masked, in a block of its own, which goes on after it; the length read again */
int by_day(int on) {
  int r = 0;
  if (on) { unsigned int fathoms, again = 41; DAY(fathoms); char *rope = __builtin_alloca(fathoms & 127); rope[fathoms - 1] = 9; sank(4); r = rope[fathoms - 1] + fathoms + again; }
  sank(5);
  return r;
}
/* an array of a known length in the block, which both sides of the place name */
int three(int on, int n) {
  int sum = 0;
  if (on) { int legs[3] = { 1, 2, 3 }, most = 0; char *net = __builtin_alloca(n); net[0] = 5; legs[1] = 9; for (int i = 0; i < 3; i++) most += legs[i] * net[0]; sum = most; }
  return sum + n;
}
/* as the last word */
int last_word(int who) { return ({ char *slate = __builtin_alloca(who); slate[who - 1] = 'z'; sank(6); slate[who - 1]; }); }
/* A number's last digits on a slate, as many as its last three bits say and one more: how many of them stand where the same one stands read from behind. A number that ten divides gets no slate. */
int from_behind(unsigned int number)
{
	int same;

	if ((same = ({
		    int alike = 0;

		    if (number % 10) {
			    unsigned int digits = (number & 7) + 1, rest = number;
			    char *slate = __builtin_alloca(digits);

			    for (unsigned int i = 0; i < digits; i++, rest /= 10)
				    slate[i] = '0' + rest % 10;
			    for (unsigned int i = 0; i < digits; i++)
				    alike += slate[i] == slate[digits - 1 - i];
			    told("digits", digits);
		    }
		    alike;
	    })) > 3)
		sank(same);
	return same;
}
