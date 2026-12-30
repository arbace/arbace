#include <stdio.h>
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
u32 grown (u32, u32, u32, u32 *), around_it (u32); int misses (int, int, int), short_of (int), short_of_two (void), clobbered (int, int, int), among (int), bytes_of (int); void stripes (void *, int, int), mirror (int), lacking (int); u16 year (void); u8 low (int); extern u32 stock[4], cell;
int ways (int), idle (int);
int main (void)
{
	u32 r; char b[] = "own words, no more";
	printf ("%u ", grown (700, 11, 10, &r)); printf ("%u %d %d %d\n", r, misses (3, 4, 20), misses (3, 4, 21), misses (-1, 0, 0));
	stripes (b + 1, 'p', 4); mirror (3); mirror (40); printf ("%s %u %u %u %d %d %d %d\n", b, stock[0], stock[1], stock[2], short_of (37), short_of (38), short_of (-1), short_of_two ());
	lacking (0x5a7); printf ("%d %d %d %d %d %d %u %u\n", clobbered (3, 4, 5), year (), among (39), low (0x1234), bytes_of (0x1234), low (-1), cell, around_it (21));
	printf ("%d %d %d %d %d\n", ways (5), ways (-1), ways (-9), idle (0), idle (21));
	return 0;
}
