/* keep: = 9 */
typedef int num;
static num late;
static num (__attribute__((unused)) late) = 9;
int f(void) { return late; }
