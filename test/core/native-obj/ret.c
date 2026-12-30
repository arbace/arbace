/* Our own writing (knative-1226): the address a function returns to, and to whom: read as the machine has it, in both of a value's places.
 * nobj-section: caller_a AX
 * nobj-opts: -fPIC -fcf-protection=full -mcmodel=kernel -mindirect-branch=keep -fno-pic -fcf-protection=none
 */
extern void note(const char *what, const void *at);
__attribute__((noinline)) long plain(long k) { note("plain", __builtin_return_address(0)); return k + 1; }
static __attribute__((noinline)) const void *whence(int k) { const void *r = __builtin_return_address(0); return k ? r : 0; }
__attribute__((section("caller_a"))) long first(long k) { note("whence", whence(1)); note("none", whence(0)); return plain(k) * 2; }
__attribute__((section("caller_b"))) long second(long k) { note("whence", whence(3)); return plain(k) * 3; }
