/* ci-run verdict: exit 0. A string literal as the program's last static (queue 781, review 780's incidental finding): crt's
   read-only data ended at that literal's last byte, and musl's word-at-a-time readers (memchr, under printf's %s and strnlen,
   and strlen) read the whole aligned word that holds the terminator, so the word's bytes past the literal's end faulted
   (SIGSEGV, status 139) where a machine maps whole pages. The literal is the last static by two arrangements of ci's link
   (arbace.c.build's link-text): the functions' commands follow java.util.HashMap's order of their keys, and an external
   function's key is its name, whose spread hash (h ^ h >>> 16) here ends in sixteen one bits, the last bucket of every table
   up to 65536 functions, its literals placed after every other function's; and in its body the literal follows a char32_t
   literal, 4-byte aligned and 4-byte long a character, so the tail starts on a multiple of 4 and its 15 bytes end 3 bytes
   past one, never on a word's end. Literals of each length mod 16 (0 to 15 characters, none of them last) are read the same
   way. Checks itself: printf's, strlen's and memchr's lengths of each; a difference is printed and the status is 1. Its
   output:
     the last static: rodata tail 14
     rodata-tail: 16 lengths and the last static read whole */
#include <stdio.h>
#include <string.h>
#include <uchar.h>

static int bad;

static void want(const char *what, int i, long got, long exp) {
  if (got != exp) { bad++; printf("%s %d: %ld, want %ld\n", what, i, got, exp); }
}

static const char *const lens[16] = {
  "", "1", "12", "123", "1234", "12345", "123456", "1234567", "12345678", "123456789", "123456789a", "123456789ab",
  "123456789abc", "123456789abcd", "123456789abcde", "123456789abcdef"
};

/* the program's last static: this function's literals come last (its name's hash, above), the tail after the wide one */
const char *rodata_tail_hrda(const char32_t **w) {
  *w = U"wide";
  return "rodata tail 14";
}

int main(void) {
  char buf[64];
  for (int i = 0; i < 16; i++) {
    int n = snprintf(buf, sizeof buf, "%s", lens[i]);
    want("printf", i, n, i);
    want("strlen", i, (long)strlen(lens[i]), i);
    want("memchr", i, (const char *)memchr(lens[i], 0, sizeof buf) - lens[i], i);
  }
  const char32_t *w;
  const char *t = rodata_tail_hrda(&w);
  printf("the last static: %s\n", t);
  want("tail strlen", 0, (long)strlen(t), 14);
  want("tail memchr", 0, (const char *)memchr(t, 0, sizeof buf) - t, 14);
  want("tail snprintf", 0, snprintf(buf, sizeof buf, "%s", t), 14);
  want("wide", 0, (long)w[0], 'w');
  printf("rodata-tail: %s\n", bad ? "differs" : "16 lengths and the last static read whole");
  return bad != 0;
}
