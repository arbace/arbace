// The search phase (eh-search-1224): what an exception leaves behind when nothing takes it, and when something does; g++ 15.2's lines.
// Each case that ends in std::terminate leaves its handler by a longjmp to main; the last ends the program.
#include <coroutine>
#include <csetjmp>
#include <cstdio>
#include <cstdlib>
#include <exception>
#include <stdexcept>
#include <pthread.h>
struct D { const char *n; ~D () { std::printf (" ~%s", n); } };
struct B { virtual ~B () {} }; struct C : B {};
static std::jmp_buf jb, top;
static bool last, thread;
static void h () { std::printf (" handler %d\n", std::current_exception () != nullptr); if (last) { std::fflush (stdout); std::_Exit (7); } if (thread) pthread_exit (nullptr); std::longjmp (top, 1); }
static void leaf (int k) { D d{"leaf"}; if (k) throw C (); }
static inline __attribute__ ((always_inline)) void in (int k) { D d{"in"}; if (k == 1) throw 1; if (k == 2) throw C (); }
static void rethrow () { D d{"inner"}; try { throw 1; } catch (int) { std::printf (" caught"); throw; } }
static void at () { D d{"at"}; throw 2; }
struct T { ~T () noexcept (false) { D d{"T"}; throw 3; } };
static void deep () { try { std::longjmp (jb, 1); } catch (...) { std::printf (" deep"); } }
static void below () noexcept { leaf (1); }
static int loop (int n) {
  int s = 0;
  for (int i = 0; i < n; i++) try { D d{"l"}; if (i % 2) throw i; s += 10; } catch (int e) { s += e; }
  return s;
}
static void two (int k) { try { try { leaf (k); } catch (int) { std::printf (" int"); } leaf (k); } catch (B &) { std::printf (" B"); } }
static inline __attribute__ ((always_inline)) void both (int k) { try { D d{"both"}; if (k) leaf (k); throw 6; } catch (int e) { std::printf (" %d", e); if (k == 0) throw; } }
struct co {
  struct promise_type {
    co get_return_object () { return {std::coroutine_handle<promise_type>::from_promise (*this)}; }
    std::suspend_always initial_suspend () noexcept { return {}; }
    std::suspend_always final_suspend () noexcept { return {}; }
    void return_void () {}
    void unhandled_exception () { std::printf (" unhandled"); throw; }
  };
  std::coroutine_handle<promise_type> h;
};
static co gen () { D d{"co"}; try { co_await std::suspend_always{}; throw 8; } catch (int e) { std::printf (" co%d", e); } co_await std::suspend_always{}; leaf (1); }
static void resume (co &c) { try { D d{"r"}; c.h.resume (); } catch (int) { std::printf (" no"); } }
static void *run (void *) { D d{"run"}; try { leaf (1); } catch (int) { std::printf (" no"); } return nullptr; }
static void ints (int k) { D d{"ints"}; try { leaf (k); } catch (int) { std::printf (" int"); } }
static void one (int k) {
  D o{"one"};
  switch (k) {
    case 1: leaf (1); break;                                                        // nothing catches
    case 2: rethrow (); break;                                                      // rethrown, nothing catches
    case 3: try { leaf (1); } catch (int) { std::printf (" no"); } break;           // another type's handler
    case 4: case 14: return;                                                        // (the last, 22)
    case 5: try { T t; throw 1; } catch (...) { std::printf (" no"); } break;       // a destructor throws in a cleanup
    case 6: if (!setjmp (jb)) deep (); else leaf (1); break;                        // a scope a longjmp left
    case 7: { std::exception_ptr p = std::make_exception_ptr (1); D d{"p"}; std::rethrow_exception (p); }
    case 8: try { below (); } catch (...) { std::printf (" no"); } break;           // a frame below a noexcept one
    case 9: try { in (2); } catch (B &) { std::printf (" B"); } try { in (1); } catch (B &) { std::printf (" no"); } break; // inlined
    case 10: try { leaf (1); } catch (B &) { std::printf (" B"); leaf (1); } break;  // thrown out of a handler
    case 11: try { leaf (1); } catch (B &) { try { throw 5; } catch (int e) { std::printf (" %d", e); } throw; } break; // nested, then rethrown
    case 12: try { throw 1; } catch (int) { D d{"h"}; try { leaf (1); } catch (int) { std::printf (" no"); } } break;
    case 13: { struct S { ~S () { try { leaf (1); } catch (B &) { std::printf (" s"); } } }; try { S s; throw 1; } catch (int) { std::printf (" int"); } leaf (1); break; }
    case 15: { volatile int n = 0; try { D d{"sj"}; if (setjmp (jb) == 0) deep (); else if (n++ == 0) leaf (1); } catch (B &) { std::printf (" B"); } leaf (1); break; }
    case 16: try { both (1); } catch (B &) { std::printf (" B"); } try { both (0); } catch (B &) { std::printf (" no"); } break; // a try inlined in a try
    case 17: { co c = gen (); c.h.resume (); try { resume (c); resume (c); } catch (B &) { std::printf (" B"); } c.h.destroy (); break; }
    case 18: { co c = gen (); c.h.resume (); resume (c); resume (c); break; }          // the coroutine's exception, taken by nobody
    case 19: { pthread_t t; thread = true; pthread_create (&t, nullptr, run, nullptr); pthread_join (t, nullptr); thread = false; break; }
    case 20: try { try { throw; } catch (int) { std::printf (" no"); } } catch (B &) { std::printf (" no"); } break; // nothing to rethrow
    case 21: try { ints (1); } catch (B &) { std::printf (" B"); } { D d{"after"}; throw 1; } // a frame that would have taken it, left by another
    case 22: last = true; std::atexit (at); try { std::exit (0); } catch (int) { std::printf (" no"); } break;
    default: std::printf (" %d", loop (4)); two (0); two (1);
             try { std::throw_with_nested (std::runtime_error ("r")); } catch (std::exception &e) { std::printf (" %s", e.what ()); }
             if (!setjmp (jb)) deep (); try { leaf (1); } catch (B &) { std::printf (" after"); }
  }
  std::printf (" end");
}
int main () {
  std::set_terminate (h);
  for (volatile int k = 0; k < 23; k = k + 1) if (!setjmp (top)) { std::printf ("%d:", k); one (k); std::printf ("\n"); }
}
