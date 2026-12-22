/* { dg-do compile } */
/* gcc 15.2: an array's size folded with c_fully_fold under -ftrapping-math (gcc/c/c-decl.cc:7361), no constant for 1e10
   (gcc/fold-const.cc:2274-2276), and a size that is no INTEGER_CST at file scope is an error (gcc/c/c-decl.cc:7404-7408).
   Queue 814, review 814's H1; doc/c/SPEC.md §13.1. Expected: refused (gcc's -fsyntax-only owed to the oracle tier); Arbace's
   checker has no file-scope variably modified error, its builder refuses the program ("size of an incomplete type"). */
int a[(unsigned char)5000000007.0 + 1]; /* { dg-error "variably modified 'a' at file scope" } */
int main(void) { return sizeof a != 0; }
