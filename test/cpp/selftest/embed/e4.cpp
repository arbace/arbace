int f(int);
#if __has_embed("d.bin")
int y = 1;
#endif
#embed "d.bin" limit(1)
int z;
#embed __FILE__ limit (5)