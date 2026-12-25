// cpp-words-2-1224 (the dropped words' weav, wea2, wea3): GNU's weak on an extern variable's declaration, in either spelling, makes
// its address null when nothing defines it (before, dropped: an undefined reference at the link); [[gnu::weak]] after a function's
// parameters appertains to its type and is ignored, the function not weak (g++ 15.2's warning, clang++ 23's too; NAME.defs, no `weak` in w8's definition); weak on a
// function's declaration, a kept word, the control (weaf)
extern "C" int printf(const char *, ...);
extern int w1 __attribute__((weak)); [[gnu::weak]] extern int w5; extern int w7 [[gnu::weak]]; extern "C" [[gnu::weak]] int w6(); int w8() [[gnu::weak]]; int w8() { return 0; }
extern "C" int w2() __attribute__((weak)); extern "C" __attribute__((weak)) int w3();
int main() { printf("%d %d %d %d %d %d %d\n", &w1 == nullptr, &w5 == nullptr, &w7 == nullptr, &w6 == nullptr, &w8 == nullptr, &w2 == nullptr, w3 ? 1 : 0); }
