/* The four ways a kernel's options guard what a pointer reaches: endbr64 where a pointer may come to (-fcf-protection=branch), a call by a register and a return each through a function
   of the kernel's (-mindirect-branch=thunk-extern, -mfunction-return=thunk-extern), the first with a prefix (-mindirect-branch-cs-prefix), and room before each function for the kernel to
   write into (-fpatchable-function-entry=16,16). (The names: __x86_indirect_thunk_r11, __x86_return_thunk.) Its other side has the two functions and counts who comes by; what is in the code is asked by thunks.py. Our own writing: a ferry's piers. */
/* nobj-opts: -mno-red-zone -fcf-protection=branch -mindirect-branch=thunk-extern -mindirect-branch-register -mindirect-branch-cs-prefix -mfunction-return=thunk-extern -fpatchable-function-entry=16,16 -fzero-call-used-regs=used-gpr */
/* nobj-regs: body */
/* nobj-fn-align: 16 */
/* nobj-section: .init.text AX */
/* nobj-mutant: mark-none */
/* nobj-mutant: mark-held */
/* nobj-mutant: mark-nocf */
/* nobj-mutant: ret-bare */
/* nobj-mutant: call-bare */
/* nobj-mutant: cs-none */
/* nobj-mutant: room-none */
/* nobj-mutant: room-row */
/* nobj-mutant: room-routine */
/* nobj-mutant: clear-statement */
typedef long (*pier)(long);
struct cargo { long crates[600]; };
#define APART __attribute__((noinline))
/* a table alone has its address */
static APART long north(long a) { return a * 3 + 1; }
static APART long south(long a) { return a - 9; }
const pier piers[2] = { north, south };
/* only called */
static APART long rope(long a) { __asm__ volatile("" : : : "memory"); return a ^ 21; }
/* its address given away by code, with a word that it has no mark */
static APART __attribute__((nocf_check)) long buoy(long a) { return a + 100; }
__attribute__((nocf_check)) long shoal(long a) { return a * 2; }
/* nobody's, but said to be used */
static __attribute__((used)) long wreck(long a) { return -a; }
/* it calls nothing */
long leaf(long a) { return a * 7 + 2; }
long land(pier at, long a) { return at(a) + 1; }
long tour(long i, long a) { return piers[i & 1](a) + rope(a); }
pier lend(void) { return (pier) buoy; }
/* a second name of one place */
long quay(long a) { return a / 3; }
extern __typeof__(quay) wharf __attribute__((alias("quay")));
__attribute__((section(".init.text"))) long early(pier at, long a) { return at(a) + 2; }
/* aligned past the room: it is the room that stands there */
__attribute__((aligned(64))) long wide(long a) { return a + 64; }
/* long enough that a routine of the runtime does it, or memcpy */
void load(struct cargo *to, const struct cargo *from) { *to = *from; }
/* the word of one function against the options; where the start's code stands, for elsewhere a kernel's check has nothing bare */
#define START __attribute__((section(".init.text")))
START __attribute__((indirect_branch("keep"))) long open_call(pier at, long a) { return at(a) + 4; }
START __attribute__((function_return("keep"))) long open_return(long a) { return a + 5; }
/* a statement whose text has a way back of its own: it stays as it is written, and nothing is cleared before it, for what it carries there is the text's */
START long tagged(long a) { long tag; __asm__ volatile("call 2f\n\tjmp 3f\n2:\tleaq 40(%1), %%r9\n\tretq\n3:\tmovq %%r9, %0" : "=r"(tag) : "r"(a) : "r9", "cc", "memory"); return tag ^ 1; }
/* nobj-ways-bare: open_call open_return tagged */
