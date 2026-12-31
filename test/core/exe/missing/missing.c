/* gone has no definition anywhere, and main calls it when it is given an argument: a link refuses the program, naming gone, main and this file. */
int gone(int);
int main(int argc, char **argv) { (void)argv; if (argc > 5) return gone(argc); return 0; }
