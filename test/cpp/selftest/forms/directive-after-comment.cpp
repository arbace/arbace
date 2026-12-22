// after-tag 254: a comment is white space: a directive after one at the line's beginning is a directive, kept (the print had
// dropped it, and A kept its first value)
#define A 1
 /* c */ #undef A
/* two
   lines */ #define A 2
int x; /* not at the beginning */ int y;
int main() {
  /* c */ #undef A
  /* d */ #define A 3
  return A - 3 + x + y;
}
