/* Our own writing. nobj-refused: the type of __builtin_saveregs, which the checker doesn't know */
int inked (void) { return sizeof (__builtin_saveregs ()); } /* a printer's ink by the size of its pad: 8, gcc's; nothing calls the function here, so it was an int's 4 */
