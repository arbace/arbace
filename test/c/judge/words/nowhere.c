/* c-words-1224: an object nothing defines, not weak: gcc's link refuses it ("undefined reference to `nowhere'"), ci's took address 0
   without a word under bin/ci run (its link not bound to an id). Refused by the link by name. */
extern int nowhere;
int main (void) { return nowhere; }
