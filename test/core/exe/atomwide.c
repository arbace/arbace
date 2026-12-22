/* An atomic object the machine reads and writes by no one instruction: gcc calls libatomic, whose lock an executable has not. */
_Atomic long double x;
int main(void) { x = 1; return (int) x; }
