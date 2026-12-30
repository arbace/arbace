/* Our own writing (krev-1226). nobj-refused: a function that saves no register */
extern __attribute__((no_callee_saved_registers)) void spoils(void);
int keeps(int x) { spoils(); return x; }
