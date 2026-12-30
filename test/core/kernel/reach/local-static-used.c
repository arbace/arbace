/* dropped: kept_one */
static void never(void) { static int kept_one __attribute__((used, section("mine"))) = 4; }
int f(void) { return 0; }
