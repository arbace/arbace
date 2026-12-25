/* c-words-1224: __builtin_return_address (1), the caller's caller's: ci keeps no such frame, refused by name (gcc -O0 walks the
   frame pointers). */
int main (void) { return __builtin_return_address (1) == 0; }
