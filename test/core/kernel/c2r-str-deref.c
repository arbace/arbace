/* A string literal dereferenced or stepped (c-real-1223; Lua 5.4.4's *LUA_PATH_SEP, `*";"`): its static's pointer, as an indexed
   one's, a program of bin/core-kernel c2r-sample, equal to ci's run. Refused by name before (pointer: a dereference of no
   pointer, an offset of no pointer). C2R_FAULT str-deref: refused again. gcc 15.2.0, -O0 and -O2: the lines below.
   c2r-run: equal */
#include <stdio.h>
#include <wchar.h>

#define SEP ";"
#define MARK "-"

static char *next(char **path, char *end) {
  char *name = *path;
  if (name == end) return NULL;
  if (*name == '\0') { *name = *SEP; name++; }
  char *sep = name;
  while (sep != end && *sep != *SEP) sep++;
  if (sep != end) *sep = '\0';
  *path = sep;
  return name;
}
static int mark(const char *s) { return *s == *MARK ? *"yes" : *"no" + *("ab" + 1); }
static wchar_t wide(void) { return *L"\x3b1" + *u8"z" + *""; }

static const char *tail = "path" + 2, *const ends[] = {1 + "xyz", "k"};
static const char *skip(int n) { return "0123456789" + n; }

int main(void) {
  char path[] = "./?.lua;/usr/?.lua;x", *p = path, *end = path + sizeof path - 1, *n;
  while ((n = next(&p, end)) != NULL) printf("[%s]", n);
  printf(" %d %d %d %zu\n", mark("-x"), mark("x"), (int)wide(), sizeof *"abc");
  printf("%s %s %s %s\n", tail, ends[0], ends[1], skip(7));
  return *"!" - 33;
}
