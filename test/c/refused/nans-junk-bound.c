/* { dg-do compile } */
/* gcc 15.2: __builtin_nans of a tag real_nan does not read ("junk") is no constant (fold_const_builtin_nan declines it, the call
   stays), so __builtin_isnan of it is UNORDERED_EXPR over a call, and an array's size that is no INTEGER_CST at file scope is an
   error (gcc/c/c-decl.cc:7404-7408). llvm-direct-cures-1223, a80665d's F2: the checker's fold of the classifiers took any nans
   call's signaling NaN for a constant; it takes a tag real_nan reads alone now (:snan-const). Expected: refused (gcc's
   -fsyntax-only owed to the oracle tier). */
int d1[__builtin_isnan(__builtin_nans("junk")) + 1]; /* { dg-error "variably modified 'd1' at file scope" } */
int main(void) { return sizeof d1 != 0; }
