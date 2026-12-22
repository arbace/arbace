/* the control: a nameless parameter's mode in its type name's specifiers counts (queue 873: a parameter's mode counts in its
   function's type in every place, gcc 15.2), so it is not refused; gcc 15.2's run of this program: 0 (main's, queue 884) */
int f (int __attribute__ ((mode (DI))));
int f (long x) { return sizeof x; }
int main (void) { return f (1) != 8; }
