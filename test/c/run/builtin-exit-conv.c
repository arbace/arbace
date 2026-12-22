/* ci-run verdict: exit 3. __builtin__Exit converts its argument to int, as its prototype has it (queue 854's small round, F4;
   gcc 15.2's builtins.def: BUILT_IN__EXIT2, BT_FN_VOID_INT): 3.9 is 3. ci's checker knew the builtin's result type alone, so
   the double was passed as one and the status was 0. gcc 15.2's run is owed to the oracle tier (bin/ci record-ref --corpus
   ci-run --only builtin-exit-conv.c). */
int
main (void)
{
  volatile double status = 3.9;
  __builtin__Exit (status);
  return 1;
}
