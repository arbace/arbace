/* object-bytes-anywhere.c's harness. Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned long size;
struct row { int at; char name[24]; int end; char last[8]; };
struct open { int n; char tail[]; };
int print_some(char *, int);
void blocks(int, int), sacks(int, int), named(int), behind(struct row *, struct open *, int);
size keep(char *, int, size);
static int turn; static const int turns[] = { 3, 4, 5, 6, 0, 20, 0, 21, 1, 1 };
int next(void) { return turns[turn++ % 10]; }
void *fetch(size n) { return calloc(1, n + 4096); }
void *fetch_more(size n) { return calloc(1, n + 4096); }
void give(void *p) { free(p); }
void use(void *p) { *(char *)p = 0; }
void note(int k, long all, long part) { printf("%d: %ld %ld\n", k, all, part); }
void too_long(long all, size n) { printf("too long: %ld < %lu\n", all, n); }
void put(void *to, const void *from, size n) { (void)to; (void)from; printf("put %lu\n", n); }
int main(void) { char to[8]; struct row r = { 0 }; int n = print_some(to, 9); printf("= %d\n", n); n = print_some(to, 2); printf("= %d\n", n);
  blocks(1, 2); sacks(3, 0); sacks(3, 1); named(3); behind(&r, (struct open *)&r, 1); printf("%lu\n", keep(to, 1, 9)); return 0; }
