/* c-words-roads-1224: an object nothing defines, not weak (c-words-1224's test/c/judge/words/nowhere.c): gcc's link refuses it
   ("undefined reference to `nowhere'"), and so do ci's check and cgo's road since c-words-1224, linked under the program's id
   (arbace.c.runtime's check-unresolved). c2r's link of the C was unbound: nowhere at 0 on both sides, both runs faulting, a
   hollow both-fault where gcc gives no program. Refused by name now, the link's words (C2R_FAULT link-unbound: translated, these
   pins fail). Arbace's own, EPL-1.0.
   c2r-expect: (program) c2r-symbol the link: 1 object that neither the program nor musl defines (nowhere)
   c2r-refused: c2r-symbol */
extern int nowhere;
int main (void) { return nowhere; }
