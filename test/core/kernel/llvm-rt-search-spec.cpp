// The search phase (eh-search-1224) at C++14's exception specifications: a filter is taken by its types, and one not met is a handler
// of the search (std::unexpected runs in the function whose specification it is, the frames below it left); g++ 15.2's lines.
#include <csetjmp>
#include <cstdio>
#include <exception>
struct D { const char *n; ~D () { std::printf (" ~%s", n); } };
struct B { virtual ~B () {} }; struct C : B {};
static std::jmp_buf top;
static int u;
static void h () { std::printf (" handler %d", std::current_exception () != nullptr); std::longjmp (top, 1); }
static void un () { std::printf (" unexpected"); if (u == 1) throw 1; if (u == 2) throw C (); if (u == 3) std::terminate (); }
static void leaf (int k) { D d{"leaf"}; if (k == 1) throw 1; if (k == 2) throw C (); }
static void none (int k) throw () { D d{"none"}; leaf (k); }
static void ints (int k) throw (int) { D d{"ints"}; leaf (k); }
static void bad (int k) throw (std::bad_exception) { D d{"bad"}; leaf (k); }
static void one (int k) {
  D o{"one"};
  switch (k) {
    case 0: none (0); ints (0); break;
    case 1: ints (1); break;                                                          // let through, nothing catches
    case 2: try { ints (1); } catch (int) { std::printf (" int"); } break;
    case 3: u = 0; none (1); break;                                                   // unexpected returns: terminate
    case 4: u = 3; ints (2); break;
    case 5: u = 1; try { ints (2); } catch (int) { std::printf (" int"); } break;     // its throw is let through
    case 6: u = 1; ints (2); break;                                                   // and nothing catches it
    case 7: u = 2; try { ints (2); } catch (B &) { std::printf (" no"); } break;      // its throw isn't
    case 8: u = 2; try { bad (1); } catch (std::bad_exception &) { std::printf (" bad"); } break;
    case 9: u = 2; bad (1); break;
  }
  std::printf (" end");
}
int main () {
  std::set_terminate (h); std::set_unexpected (un);
  for (volatile int k = 0; k < 10; k = k + 1) { if (!setjmp (top)) { std::printf ("%d:", k); one (k); } std::printf ("\n"); }
}
