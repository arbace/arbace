/* 879's review 5: gcc 15.2 gives 8 (main, 2026-12-20); ci did not apply the mode and gave 4 */
int main (void) { return sizeof (int __attribute__ ((mode (DI)))) != 8; }
