/* Our own writing (kclean3-1228): a const oven's field that its initializer leaves 0, where the oven must have a tray.
 * nobj-refused: a call of wrong is reached
 */
extern void wrong(void) __attribute__((error("an oven with no tray")));
struct oven { unsigned heat; long lit; short trays; int door; char loaves[]; };
int bakes(int k) { const struct oven o = { .door = 1, .heat = 230 }; if (o.trays < 1) wrong(); return k - 7; }
