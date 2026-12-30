/* Our own writing: what a guard says of a local, asked by an assertion. Without the rule the unit is refused, gone reached.
 * nobj-no-undef: gone
 */
extern void gone(void) __attribute__((error("a debt"))); int fines;
/* whether a purse may hold a debt: no, where a guard over the place says that it holds something and nobody has reached into it since */
#define DEBT(purse) (!__builtin_constant_p((purse) < 0L) || (purse) < 0L)
/* half of the purse stays at one stall, a third of it at the next, till it is empty; the purse is looked at in the hand */
int market(int coins, int stall) {
  int bill = 0;
  while (coins > 0) {
    __auto_type hand = coins;
    if (DEBT(hand)) gone();
    const int part = 2 + (stall++ & 1);
    const int goes = coins - hand / part;
    bill = bill * 7 + goes; coins -= goes; }
  return bill; }
/* the guard the second part of a condition; what is lent may make a debt */
int lent(int coins, int friends) {
  int left = -1;
  if (friends != 0 && coins >= 2) { if (DEBT(coins)) gone(); left = ({ __auto_type each = coins; if (DEBT(each)) gone(); each / friends; }); coins -= 12; if (!DEBT(coins)) left += 500; }
  return left * 10 + (coins < 0); }
/* a wager: the odd round takes a coin of what is held, the even one leaves a third; whether it is no debt is asked on the way to the choice */
#define WAGER(purse, round) ({ __auto_type held = (purse); const int odd = (round) & 1; if (DEBT(held)) gone(); odd ? held - 1 : held / 3; })
int wagers(int coins, int rounds) { int sum = 0; for (; rounds > 0; rounds--) if (coins > 3) { const int left = WAGER(coins, rounds); coins = left; sum = sum * 3 + coins; } return sum; }
/* into the round by its door and by a window: through the window nobody has looked */
int week(int coins, int days) {
  int sure = 0;
  for (; days && coins > 0; days--) {
window:
    if (!DEBT(coins)) sure++;
    coins -= 4;
    if (days == 5) { days = 2; goto window; }
  }
  return sure * 100 + coins; }
/* the guard's own next part writes it */
int fined(int coins) { if (coins > 2 && (coins = coins * 2 - 9) < 4) { if (!DEBT(coins)) fines += 7; return coins * 10 + fines; } return fines; }
