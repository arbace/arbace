#pragma once
#ident "x"
#sccs "y"
#pragma GCC visibility push(hidden)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused"
#pragma scalar_storage_order big-endian
#pragma STDC FP_CONTRACT ON
#pragma omp parallel for
#pragma nosuch pragma
#line 9 "z.cpp"
struct S { int i; };
#pragma GCC diagnostic pop
#pragma GCC visibility pop
int main() { S s = {1}; return s.i; }
