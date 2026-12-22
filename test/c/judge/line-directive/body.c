/* item 406: a #line inside a body: the static assertion's error is at line 500 */
int main (void)
{
  int a = 1;
#line 500
  _Static_assert (0, "in body");
  return a;
}
