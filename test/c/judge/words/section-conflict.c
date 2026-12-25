/* c-words-1224: a section of a read-only and a writable object: gcc's "section type conflict" (varasm.cc's get_section). Refused by
   name at the link (arbace.c.build's section-blocks!). */
static const int r __attribute__ ((section ("mixed"), used)) = 1;
static int w __attribute__ ((section ("mixed"), used)) = 2;
extern int __start_mixed[];
int main (void) { return __start_mixed[0] + w - r - 1; }
