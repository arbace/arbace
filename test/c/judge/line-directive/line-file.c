/* item 406: `#line N "FILE"`, the directive ending after a block comment that spans a new-line (phase 3: the comment is one
   space): the next line is 200; a body's #line: 300 */
#line 200 "other.c" /* a comment
   that ends here */
_Static_assert (0, "after line-file");
int main (void)
{
#line 300
  _Static_assert (0, "in body");
  return 0;
}
