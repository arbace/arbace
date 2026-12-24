/* ci-run verdict: exit 0. An alias of a thread-local object is the running thread's own, as its target is, whichever name is read or written: a
   first alias, an alias of the alias and a weak one; an alias of a plain object is every thread's. Before engine-silent-1224 each thread's
   alias was the main thread's object, and the native executable's alias was address 0. Checks itself. */
#include <pthread.h>
#include <stdio.h>

extern _Thread_local int first __attribute__((alias("own")));
extern _Thread_local int second __attribute__((alias("first")));
extern _Thread_local int light __attribute__((weak, alias("own")));
extern int shared2 __attribute__((alias("shared")));
_Thread_local int before = 3;
_Thread_local int own = 7;
int shared = 5;

static int bad;
static void is(const char *what, long got, long want) {
  if (got != want) { printf("%s: %ld, not %ld\n", what, got, want); bad = 1; }
}
static void *thread(void *main_own) {
  is("the thread's alias at its start", first, 7);
  is("its address is the object's", &first == &own && &second == &own && &light == &own, 1);
  is("its address is not the main thread's", (void *)&second != main_own, 1);
  first += 10; second += 100; light += 1000; shared2++;
  is("the thread's object", own, 1117);
  is("the object before it", before, 3);
  return 0;
}
int main(void) {
  pthread_t t;
  first++;
  is("the main thread's object", own, 8);
  if (pthread_create(&t, 0, thread, &own)) return 2;
  pthread_join(t, 0);
  is("the main thread's, after", own, 8);
  is("its second alias", second, 8);
  is("the plain object", shared, 6);
  return bad;
}
