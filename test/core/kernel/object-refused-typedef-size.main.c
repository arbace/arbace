/* object-refused-typedef-size.c's harness: c2r refuses that file by name, so this runs for its mutant alone (core-kernel c2r-objects-judge).
   The size stands in a page nobody may read: its read is a fault, counted, after which the page is readable. Arbace's own, EPL-1.0. */
#include <signal.h>
#include <stdio.h>
#include <sys/mman.h>
typedef volatile int port_t;
int once(port_t *p, int *row);
int inner(port_t *p, int *grid);
int plain(int n, int *row);
static int *page;
static volatile sig_atomic_t reads;
static void fault(int s) { (void)s; reads++; mprotect(page, 4096, PROT_READ | PROT_WRITE); }
static void shut(void) { reads = 0; mprotect(page, 4096, PROT_NONE); }
int main(void)
{
	int row[2] = { 5, 6 }, a, b;
	page = mmap(0, 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
	if (page == MAP_FAILED) return 1;
	page[0] = 2;
	signal(SIGSEGV, fault);
	shut(); a = once(page, row); printf("once %d reads %d\n", a, (int)reads);
	shut(); b = inner(page, row); printf("inner %d reads %d\n", b, (int)reads);
	printf("plain %d\n", plain(2, row));
	return 0;
}
