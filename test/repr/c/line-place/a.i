# 1 "a.c"
enum e { ONE,
# 3 "a.c"
  TWO };
int g(int);
# 5 "a.c"
int t[] = { 1,
# 7 "a.c"
  2 };
int f(int x)
{
  if (x == ONE)
    g(1);
  else
# 9 "a.c"
    if (x > 2)
      g(2);
  if (x == TWO)
#line 12
    g(3);
  if (x == 7) {
    g(7);
  } else {

# 13 "a.c"
    if (x == 8)
      g(8);
  }
  while (x)
# 14 "a.c"
    x--;
  do
# 16 "a.c" 3 4
    { g(4); }
  while (0);
  switch (x) {
  case 1:
# 19 "a.c"
    g(5);
# 20 "a.c"
  }
  return x;
}
