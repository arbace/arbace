// What a noexcept function does to its own objects when an exception would leave it: nothing, as g++ and clang do: std::terminate is
// called before they are destroyed ([except.terminate]/2 leaves it open); those of the functions below it are destroyed. A plain
// object, one of an inner block, a handler's, and one whose destructor may throw; the terminate handler ends each child's program
// (eh-search-1224: our generator's landing pad ran the function's own cleanups first).
extern "C" int printf (const char *, ...);
extern "C" int fflush (void *);
extern "C" int fork ();
extern "C" int waitpid (int, int *, int);
extern "C" void _exit (int);
namespace std { typedef void (*terminate_handler) (); terminate_handler set_terminate (terminate_handler) noexcept; }

struct D { const char *n; ~D () { printf (" ~%s", n); } };
struct Q { ~Q () noexcept (false) { printf (" ~Q"); } };
void t () { D d{"t"}; throw 1; }
void plain () noexcept { D a{"a"}; { D b{"b"}; t (); } t (); }
void handler () noexcept { D a{"a"}; try { t (); } catch (...) { D h{"h"}; printf (" handler"); t (); } }
void throwing () noexcept { Q q; D a{"a"}; t (); }
struct E { D m{"m"}; E () noexcept { D l{"l"}; t (); } };
void member () { D a{"a"}; E e; }
void out () { printf (" terminate\n"); fflush (0); _exit (3); }

int main ()
{
  void (*f[]) () = {plain, handler, throwing, member};
  std::set_terminate (out);
  for (int i = 0; i < 4; i++)
    {
      int st = 0, p;
      printf ("%d:", i);
      fflush (0);
      if ((p = fork ()) == 0) { f[i] (); printf (" returned\n"); fflush (0); _exit (0); }
      waitpid (p, &st, 0);
      printf ("   status %d\n", st >> 8);
    }
}
