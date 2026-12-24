/* c-static-order-1223 (core-bound's sources part): a dozen file-scope objects, internal and external, declared in this order;
   ci's builder (CI_NO_MUSL=1 bin/ci nodes) numbers their statics by the link's order, so statics-order.nodes has them 1 to 12
   as written here. A java.util.HashMap's iteration order numbered them before (672cd99d6c's presized putAll moved cross.c's
   arena from 1 to 4); with twelve keys of both kinds that order is not the written one. */

static int alpha = 1;
int bravo = 2;
static long charlie[3] = {3, 3, 3};
char delta[16] = "delta";
static double echo = 5.5;
unsigned foxtrot = 6;
static short golf[2] = {7, 7};
long hotel = 8;
static char india[4] = "ind";
int juliett[5] = {10};
static unsigned long kilo = 11;
int lima;

int main(void) {
  lima = alpha + bravo + (int)charlie[2] + delta[0] + (int)echo + (int)foxtrot + golf[1] + (int)hotel + india[0] + juliett[0]
         + (int)kilo;
  return lima == 1 + 2 + 3 + 'd' + 5 + 6 + 7 + 8 + 'i' + 10 + 11 ? 0 : 1;
}
