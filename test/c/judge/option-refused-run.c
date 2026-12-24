/* c-options-1223, D1: an option the read refuses (here -mpc64, crops-silent-2's :arith row), given as
   torture-execute/990127-2.c gives it, for the reference's x86-64; the run route must refuse it as the read does.  */
/* { dg-do run } */
/* { dg-options "-mpc64"  { target { i?86-*-* x86_64-*-* } } } */

int
main (void)
{
  return 0;
}
