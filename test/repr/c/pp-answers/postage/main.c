/* The price of a parcel. postage.h, beside this file, adds this shop's fee to the table in force; the directory of this file is among the
   -I ones too, between the table in force and last year's. */
#include "postage.h"
int price(int grams)
{
  for (int i = 0; i < STEPS; i++)
    if (grams <= step[i].up_to)
      return step[i].cents + FEE;
  return -1;
}
