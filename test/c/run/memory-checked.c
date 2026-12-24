/* ci-run verdict: exit 0. (c-front-silent-1224) gcc expands __builtin___memcpy_chk (memmove, mempcpy, memset) to the function without the size
   where the size is unknown or no less than the constant length; ci answered __has_builtin 1 for them and refused the call. */
#include <string.h>
#include <stdlib.h>
int main(void) { char d[8] = "xxxxxxx", s[8] = "abcdefg"; int k = 0;
 if (__builtin___memcpy_chk(d, s, 4, __builtin_object_size(d, 0)) != d || memcmp(d, "abcdxxx", 8)) return 1;
 if (__builtin___mempcpy_chk(d, s, ++k + 4, -1) != d + 5 || k != 1 || memcmp(d, "abcdexx", 8)) return 2;
 if ((char *)__builtin___memmove_chk(d + 1, d, 3, 7) != d + 1 || memcmp(d, "aabcexx", 8)) return 3;
 if (__builtin___memset_chk(d, 'q', 2, 8) != d || memcmp(d, "qqbcexx", 8)) return 4;
 return 0; }
