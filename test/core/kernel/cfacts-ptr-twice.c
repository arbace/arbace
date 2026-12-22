// Read as two units of one program (test/core/cfacts.ae raises it twice): what each parameter then answers. A weak function may
// stand in both, and the linker keeps one: which body a call reaches is not the unit's to say. A static function is each unit's own.
__attribute__((weak)) int both(const int *p) { return *p; }                   //: both.p - defined-twice
static int own(const int *p) { return *p; }                                   //: own.p ref
__attribute__((weak)) int calls(void) { int x = 1, y = 2; return both(&x) + own(&y); }
