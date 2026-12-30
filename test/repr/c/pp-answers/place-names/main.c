/* The names #line gives a file are strings, their escapes read; __FILE__ writes the name again, a new-line as an escape. */
#line 10 "north\\south\\"
const char *slashes = __FILE__;
#line 20 "tab\there, \x41\102 and \"quotes\""
const char *several = __FILE__;
#line 30 "two\nlines"
const char *lines = __FILE__;
#define PLACE "over\\there\t"
#line 40 PLACE
const char *made = __FILE__; int line = __LINE__;
#line 50 "short\0and lost"
const char *cut = __FILE__;
