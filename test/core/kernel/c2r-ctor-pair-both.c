/* Item 226's fix round (F8, the review's rv-c2rc-pair2.c): constructors in both units of a pair, the TU's and its harness's
   (c2r-ctor-pair-both.main.c): one crate's entries, in no link order of the units, refused by name. Arbace's own, EPL-1.0.
   c2r-expect: (constructors) not-yet attribute constructor or destructor in both units of a pair */
int level;
__attribute__ ((constructor)) static void up (void) { level = level * 10 + 2; }
int get (void) { return level; }
