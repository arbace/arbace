/* A raw string over several lines made a string by #: its new-lines are escapes there. */
#define TEXT(x) #x
const char *verse = TEXT(R"(one
two "three"

four\n)" + "five\n");
