/* A block's static whose initializer turns a constant's bytes about, of two, four and eight (doc/core/SPEC.md §15.3): a sundial's hours are kept in a file's order, the high byte first. gcc folds the turn of a number, of a sum and of another `static const`; beside them stands a static that points into the file's own bytes through another type,
   and one made so that the function writes, which is there for as long as the program runs. Judged with object-static-swapped.main.c. Arbace's own, EPL-1.0. */
/* c2r-printed: noon shadow struck */
/* c2r-mutant: static-swapped */
/* c2r-mutant-refused: a block-scope static's initializer not constant */
static const unsigned char hours[] __attribute__((__aligned__(4))) = { 0, 0, 5, 160, 0, 0, 2, 208, 0, 0, 7, 8 };
int noon(unsigned minute) {
  static const unsigned *filed = (const unsigned *)hours;
  static const unsigned twelve = __builtin_bswap32(12 * 60), after = 1 + twelve;
  if (minute == __builtin_bswap32(twelve)) return filed[1] == twelve ? 12 : -12;
  return filed[2] == minute ? 30 : (int)(after >> 24);
}
unsigned long shadow(unsigned long height, int k) {
  static const unsigned short least = __builtin_bswap16(0x3507), most = (unsigned short)(least + __builtin_bswap16(0xff12));
  static const unsigned long longest = __builtin_bswap64(0x0123456789abcde0 + 15) - most;
  static const short chill = (short)__builtin_bswap16(0x90ff);
  return height * (k & 1 ? most : least) - (longest >> k) + (unsigned long)chill;
}
long struck(int more) { static long bells = (long)__builtin_bswap16(0x0200) * 7; bells += more; return bells; }
