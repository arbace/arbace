/* { dg-do compile } */
/* { dg-options "-std=gnu23 -pedantic-errors" } */
/* Queue 838's fix round (H1): a size gcc folds from an address constant (the offsetof idiom) is no integer constant
   expression; at file scope gcc 15.2 pedwarns "variably modified 'x' at file scope" and keeps the size (c-decl.cc:7385-
   7398), an error under -pedantic-errors (gcc.dg/vla-18.c); a parameter's, a type name's and an automatic one's are not
   at file scope. */
struct S { char a[4]; int b; };
static char c1[(char *) &((struct S *) 0)->b - (char *) 0];	/* { dg-error "variably modified .c1. at file scope" } */
char c2[(unsigned long) &((struct S *) 8)->b];			/* { dg-error "variably modified .c2. at file scope" } */
char c3[sizeof (c1) == 4 ? 1 : -1];
void f (int a[(unsigned long) &((struct S *) 0)->b]);

int
main (void)
{
  char g[(char *) &((struct S *) 0)->b - (char *) 0];
  g[0] = 0;
  return g[0] + (int) sizeof (char[(unsigned long) &((struct S *) 0)->b]) - 4 + c3[0] + c2[0];
}
