/* Our own writing. A frame touched page by page as it grows is code that isn't written here: a unit that asks it gets no object without. */
/* nobj-opts: -fno-stack-clash-protection -fstack-clash-protection */
/* nobj-opts-arm64: -fno-stack-clash-protection -fstack-clash-protection */
/* nobj-refused: the option -fstack-clash-protection */
/* nobj-mutant: any-option */
extern void soak(char *);
int cellar(void) { char barrel[1500]; soak(barrel); return barrel[7]; }
