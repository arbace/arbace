#include <stdio.h>
void once(void); void body_once(int); void never(int); void never_for(int); void either(int); int always(int), left(int), value(int);
int asked(int n) { printf("asked %d\n", n); return 1; }
void step(int n) { printf("step %d\n", n); }
int main(void)
{
	once(); body_once(10); never(20); never_for(30); either(40);
	printf("%d\n", always(5)); printf("%d\n", left(6)); printf("%d\n", value(50));
	return 0;
}
