/* vfork, which musl defines and ours leaves out, for ci has none and native-exe has its own (arbace.c.runtime/executables-own): bin/ci nodes takes a
   program that calls it. Not run. */
int vfork(void);

int main(void)
{
    return vfork() < 0;
}
