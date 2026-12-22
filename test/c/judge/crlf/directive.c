/* after-tag 267: a raw string's lines are no directives, and a macro's body keeps one whole */
#define two 2
#define TEXT R"(one
#define two 3
#undef two
)" "end"
static const char a[] = R"(
#define two 4
#if 0
)", b[] = TEXT;
#define AFTER two
int main (void) { return sizeof a != 22 || sizeof b != 33 || AFTER != 2; }
