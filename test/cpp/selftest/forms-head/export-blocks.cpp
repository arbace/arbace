// std: gnu++20
// queue 872: what follows an export block is not the block's, whatever the block ends with; no program (its imports are not there)
export module m;
export { import a; }
import f1;
export { void f(); }
import f2;
export { }
import f3;
export { int a0 = 0; }
#define X 1
int b0 = X;
export { struct S { int x; }; }
export { void g() { } }
import f4;
export { namespace n { int q; } }
import f5;
export namespace k { int r; }
import f6;
export void h() { }
import f7;
export int z = 1;
import f8;
export template <class T> T id(T t) { return t; }
import f9;
export extern "C" { int c(); }
int last;
// args: -fmodules-ts
