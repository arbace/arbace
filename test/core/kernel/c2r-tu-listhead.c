/* K3's c2r, the TU shape linked by symbol (queue 828, after-tags 51 and 52): the kernel's shapes. LIST_HEAD's self-reference
   (`struct list_head name = { &name, &name }`), an ops table of the TU's static functions held by an external object, a
   static table reached only through it, an external object the TU never names (rooted by no_mangle alone, as rustc's
   collector roots it), and one the harness defines that the TU declares extern and names before its own definitions are
   met. Its harness: c2r-tu-listhead.main.c (K3-D2 (a)). Arbace's own, EPL-1.0. */
struct list_head { struct list_head *next, *prev; };
struct ops { int (*open)(int); int (*close)(int); const char *name; };

extern int h_calls;

struct list_head tu_list = { &tu_list, &tu_list };

static int my_open(int v) { h_calls++; return v + 1; }
static int my_close(int v) { h_calls++; return v * 2; }
static const struct ops my_ops = { my_open, my_close, "mine" };
const struct ops *tu_ops = &my_ops;

long tu_seen = 42;

void tu_add(struct list_head *n) {
  n->next = tu_list.next;
  n->prev = &tu_list;
  tu_list.next->prev = n;
  tu_list.next = n;
}

int tu_empty(void) { return tu_list.next == &tu_list; }
