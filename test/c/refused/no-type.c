/* Declarations that name no type, which C had as int's until 1999: gcc 15.2 refuses each by default (-Wimplicit-int), and `auto`, before C23 no more than a storage class, with them. Arbace's own. */
/* { dg-do compile } */
/* { dg-options "-std=gnu17" } */

static crates = 1; /* { dg-error "type defaults to 'int' in declaration of 'crates'" } */
const shelves = 2; /* { dg-error "type defaults to 'int' in declaration of 'shelves'" } */
extern stored (int); /* { dg-error "type defaults to 'int' in declaration of 'stored'" } */
typedef weight; /* { dg-error "type defaults to 'int' in declaration of 'weight'" } */
struct cellar { const int depth; };

auto price = 1.75; /* { dg-error "type defaults to 'int' in declaration of 'price'" } */
/* { dg-error "file-scope declaration of 'price' specifies 'auto'" "" { target *-*-* } .-1 } */

int paid (int n)
{
  auto coin = 1.75; /* { dg-error "type defaults to 'int' in declaration of 'coin'" } */
  auto int whole = 1;
  static till; /* { dg-error "type defaults to 'int' in declaration of 'till'" } */
  register hand = 3; /* { dg-error "type defaults to 'int' in declaration of 'hand'" } */
  for (auto i = 0; i < n; i++) /* { dg-error "type defaults to 'int' in declaration of 'i'" } */
    till += i;
  return coin * 4 + whole + till + hand;
}

int taken (const jar) { return jar; } /* { dg-error "type defaults to 'int' in declaration of 'jar'" } */
int counted (a, b) int a; { return a + b; } /* { dg-error "type of 'b' defaults to 'int'" } */
swept (void) { return crates + shelves; } /* { dg-error "return type defaults to 'int'" } */
