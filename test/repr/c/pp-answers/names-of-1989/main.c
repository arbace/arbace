/* Before C99 a universal character name is none: a stray backslash and a name, a macro's here. */
#define u00e9t summer
#define t wrong
#define TEXT(x) #x
#define READ(x) TEXT(x)
const char *as_written = TEXT(\u00e9t), *read = READ(\u00e9t and a\u00e9t);
