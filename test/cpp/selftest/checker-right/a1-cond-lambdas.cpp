// cpp-checker-cond-1224 (review, a32a's l1-lambda): two closures, each by its conversion to int (*)() ([over.built]/27)
extern "C" int printf(const char *, ...); int b = 1; int main() { return (b ? [] { return 3; } : [] { return 4; })(); }
