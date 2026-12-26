typedef int wide __attribute__ ((aligned (64)));
typedef int as_wide [[gnu::copy ((wide *) 0)]];
int main (void) { return _Alignof (as_wide) < _Alignof (int); }
