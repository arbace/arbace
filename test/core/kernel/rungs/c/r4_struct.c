/* rungs-by-hand, shape 4: a struct walked by pointer. The fixture's own code (Arbace's), written to the shape of the
   Benchmarks Game's binary-trees.c (NewTreeNode :22, ItemCheck :34, BottomUpTree :42, DeleteTree :52; cited, not copied):
   nodes malloc'd one at a time, each child pointer the only one to its node, a walk through -> and a release by free. */
#include <stdio.h>
#include <stdlib.h>

struct node {
  struct node *l, *r;
  int v;
};

static struct node *make(int depth, int v)
{
  struct node *t = malloc(sizeof *t);
  if (t == NULL)
    exit(2);
  t->v = v;
  t->l = depth > 0 ? make(depth - 1, 2 * v) : NULL;
  t->r = depth > 0 ? make(depth - 1, 2 * v + 1) : NULL;
  return t;
}

/* read through -> only */
static long weigh(const struct node *t)
{
  long w = t->v;
  if (t->l != NULL)
    w += weigh(t->l);
  if (t->r != NULL)
    w += 2 * weigh(t->r);
  return w;
}

static int count(const struct node *t)
{
  return t == NULL ? 0 : 1 + count(t->l) + count(t->r);
}

static void release(struct node *t)
{
  if (t == NULL)
    return;
  release(t->l);
  release(t->r);
  free(t);
}

int main(void)
{
  struct node *keep = make(5, 1);
  for (int d = 0; d <= 4; d++) {
    struct node *t = make(d, d + 1);
    printf("depth %d nodes %d weight %ld\n", d, count(t), weigh(t));
    release(t);
  }
  printf("kept nodes %d weight %ld\n", count(keep), weigh(keep));
  release(keep);
  return 0;
}
