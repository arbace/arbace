/* A function pointer moved by an integer (GNU C, doc/core/SPEC.md §15.78): a step is one byte, sizeof of a function 1; the difference of two, their order, ++ and
   compound assignment with it. Judged against gcc's object of this file, linked with object-fn-step.main.c. Arbace's own, EPL-1.0. */
/* c2r-statics: inside past */
/* c2r-mutant: fn-step */
typedef long (*Task)(long);
struct bench { Task now; Task rest[3]; };

long half(long v) { return v / 2; }
long twice(long v) { return v * 2; }
Task current = twice;
/* a static's initializer, its address known when the program is linked */
static Task past = half + 2;
static void *const inside = (void *)(twice + 3);

void *ahead(Task t, long n) { return t + n; }
void *front(int n, Task t) { return n + t; }
void *behind(Task t, unsigned char n) { return t - n; }
long apart(Task a, Task b) { return a - b; }
int order(Task a, Task b) { return (a < b) + 2 * (a >= b) + 4 * (a + 1 == b); }
int sizes(Task t) { return sizeof(*t) + 10 * sizeof(half); }

/* its value before the step, and after it */
Task walk(struct bench *b, int i)
{
	b->rest[0] = b->now++;
	b->rest[1] = --b->now;
	b->rest[i] = (b->now += 6);
	b->now -= 4;
	return b->now--;
}
void move(int n) { current += n; ++current; }
/* a place found once */
extern int next(void);
long picked(struct bench *b) { Task old = b->rest[next()]++; return b->rest[1] - old; }
/* there and back: the function again */
long run(long n, long v) { Task t = half + n; t -= n; return t(v) + (twice + n - n)(v); }
/* no function */
Task none(int k) { Task t = 0; return k ? t + 0 : t; }
long far(int n) { Task t = 0; t += n; return (long)t; }
long fixed(int k) { return k ? past - half : (char *)inside - (char *)twice; }
