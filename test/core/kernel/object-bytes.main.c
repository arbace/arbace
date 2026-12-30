/* object-bytes.c's second unit and hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <setjmp.h>
#include <stdio.h>
#include <string.h>
typedef unsigned long size;
struct packet { int kind; char name[8]; struct { short a; char tag[4]; } in; long end; };
struct parcel { char mark; int weight; long code; };
struct names { struct { char text[6]; } row[2]; char last[4]; int cut; };
extern char line[16];
void answers(size *), typed(size *, void *), nobody(size *, char *, int), narrow(size *);
int fill(unsigned, short), fill_own(unsigned), list_line(const char *), list_any(char *, const char *);
void fill_any(short *, unsigned), pack_any(unsigned char *, const struct parcel *, int), list(struct names *, const char *, const char *, const char *, int);
long pack(const struct parcel *, int);
static jmp_buf out;
void stop(size have, size want) { printf("stopped: %lu in %lu\n", want, have); longjmp(out, 1); }
#define TRY(e) do { if (!setjmp(out)) printf(#e ": %ld\n", (long)(e)); } while (0)
int main(void)
{
	size a[12];
	struct parcel p = { 5, 0x01020304, 0x1122334455667788 };
	struct names t;
	short s[8];
	char b[32] = "";
	int i;
	answers(a);
	for (i = 0; i < 12; i++) printf("%lu ", a[i]);
	typed(a, b);
	for (i = 0; i < 6; i++) printf("%lu ", a[i]);
	nobody(a, b, 1);
	for (i = 0; i < 6; i++) printf("%ld ", (long)a[i]);
	narrow(a);
	for (i = 0; i < 7; i++) printf("%lu ", a[i]);
	printf("\n");
	TRY(fill(4, 7)); TRY(fill(3, 8)); TRY(fill(2, 8)); TRY(fill(1, 8));
	TRY(fill_own(3)); TRY(fill_own(4)); TRY((fill_any(s, 8), s[7]));
	TRY(pack(&p, 3)); TRY(pack(&p, 4)); TRY(pack(&p, 5)); TRY((pack_any((unsigned char *)b, &p, 8), b[8]));
	TRY((list(&t, "ab", "abcde", "abcdef", 0), t.cut)); printf("%s %s %s %.2s\n", t.row[0].text, t.row[1].text, t.last, t.row[0].text + 3);
	TRY((list(&t, "x", "y", "abc", 1), t.row[1].text[5])); TRY((list(&t, "x", "sixsix", "z", 1), 0));
	TRY((list(&t, "seventeen", "sixsix", "abcd", 0), t.cut)); printf("%s %s %s\n", t.row[0].text, t.row[1].text, t.last);
	TRY(list_line("fifteen letters")); TRY(list_line("sixteen of them.")); TRY(line[14]);
	TRY(list_any(b, "as long as it likes to be")); TRY(b[24]);
	return 0;
}
