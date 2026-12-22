/* queue 885: 884's y01 to y09, y15 and y19 as statements of a program gcc links and runs (und and ug defined nowhere) */
extern int und (int);
extern int ug;
static int calls;
int side (void) { return ++calls; }
volatile int vn = 4;
struct S { int a, b; } gs;
void never (void) { ug; (void) ug; &ug; }
int main (void)
{
  (und, 0);
  *und;
  und == 0;
  if (!und) und (1);
  if (side () * 0) und (2);
  if (side () & 0) und (3);
  if (!&gs.b) und (4);
  if (vn * 0) und (5);
  return calls;
}
