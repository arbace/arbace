/* object-asm-key-written.c's harness: another file's buoy, and the chart. Arbace's own, EPL-1.0. */
#include <stdio.h>
struct buoy { short depth[3]; char light; long passed; } pier = { { 1, 1, 2 }, 'w', 40 };
const char chart[] = "the harbour";
int depth_at(int); char light_of(void); long passed_by(int), in_fathoms(long), apart(void); const char *on_chart(void);
int main(void)
{
	for (int k = 0; k < 3; k++) printf("%d ", depth_at(k));
	printf("%c\n", light_of());
	printf("%ld ", passed_by(2)); printf("%ld %ld\n", passed_by(5), pier.passed);
	printf("%ld fathoms, %s, %ld\n", in_fathoms(75), on_chart(), apart());
	return 0;
}
