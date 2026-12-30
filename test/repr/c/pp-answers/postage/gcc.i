struct step { int up_to, cents; };
static const struct step step[] = { { 500, 389 }, { 2000, 619 }, { 5000, 899 } };
int price(int grams)
{
  for (int i = 0; i < (int)(sizeof step / sizeof *step); i++)
    if (grams <= step[i].up_to)
      return step[i].cents + 45;
  return -1;
}
