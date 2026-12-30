/* Statements that write rows of a table while the program is assembled, each row in a section of its own that a handler, or a patcher, reads
   when the program runs: where an instruction traps and why, where a read may fail and which register is told, where a second version of some
   instructions stands, which bytes hold a constant. Every place is held as its distance from the field that holds it.
   doc/core/SPEC.md §15.34. Arbace's own, EPL-1.0. */
/* c2r-text: core::arch::asm! */
/* c2r-text: fn noted( */
/* c2r-no-text: c2r_stmt_ */
/* c2r-no-undef: c2r_stmt_ */
/* c2r-mutant: asm-sym-offset */
/* c2r-mutant: asm-text-names */
/* c2r-mutant: asm-static-mem */
/* c2r-mutant: asm-steady */
/* c2r-mutant: asm-chosen */
/* c2r-text: "movl {o1}+4(%rip), {o0:e}; addl $9, {o0:e}", o0 = */

/* 1. a door nobody fits through: the row says how bad it is, the line, what happened, in which house, and where the instruction stands */
struct mishap { unsigned short grade, line; int says, house, at; };
#define MISHAP_ROW \
  "    .section mishaps, \"a\", @progbits\n" \
  "6:  .short %c[grade], %c[line]\n" \
  "    .long %c[says] - (6b + 4), %c[house] - (6b + 8)\n"
#define MISHAP_END \
  "7:  .org 6b + %c[size]                  # a row longer than the C struct would have to go back here,\n" \
  "    .org . - (6b + %c[size] - 7b)       # a shorter one here, and no assembler does that\n" \
  "    .previous\n"
#define STUCK(words, how_bad) \
  asm(MISHAP_ROW \
      "    .long 5f - (6b + 12)\n" \
      MISHAP_END \
      "5:  ud2\n" \
      : : [says] "i" (words), [house] "i" ("Mill Lane 4"), [grade] "i" (how_bad), [line] "i" (__LINE__), [size] "i" (sizeof (struct mishap)))

int doorway(int width) {
  if (width < 0)
    STUCK("a \"negative\" width", 40);
  if (width > 900)
    STUCK("the piano doesn't fit", 7);
  return width * 2 + 1;
}

/* 2. a row and no trap: its address, and in the place of the house the third number of a shelf */
static struct { char tag[6]; int count[5]; } shelf = { "shelf", { 101, 202, 303, 404, 505 } };
const struct mishap *listed(void) {
  const struct mishap *row;
  asm(MISHAP_ROW
      "    .long 0                             # no instruction belongs to it\n"
      MISHAP_END
      "    leaq 6b(%%rip), %[row]\n"
      : [row] "=r" (row) : [says] "i" ("only listed"), [house] "i" (&shelf.count[2]), [grade] "i" (1), [line] "i" (__LINE__), [size] "i" (sizeof *row));
  return row;
}

/* 3. a read that may fail. The row's first number is the error times 16 and the register that is told it, counted from 0 along the list the
   macro walks: gcc chose the register, and only the assembler sees its name */
struct rescue { int note, at, on; };
enum { UNREADABLE = 5 };
int fetch(const int *from, int *to) {
  int trouble = 0, got;
  asm("    .macro seat_of want, sum, name, more:vararg\n"
      "    .ifc \\want, %%\\name\n"
      "    .long \\sum\n"
      "    .else\n"
      "    .ifb \\more\n"
      "    .error \"\\want is none of the sixteen\"\n"
      "    .else\n"
      "    seat_of \\want, \\sum+1, \\more\n"
      "    .endif\n"
      "    .endif\n"
      "    .endm\n"
      "    .section rescues, \"a\", @progbits\n"
      "7:\n"
      "    seat_of %k[trouble], %c[error]*16, eax, ebx, ecx, edx, esi, edi, ebp, esp, r8d, r9d, r10d, r11d, r12d, r13d, r14d, r15d\n"
      "    .long 8f - (7b + 4), 9f - (7b + 8)\n"
      "    .previous\n"
      "    .purgem seat_of\n"
      "    xorl %k[got], %k[got]               # what is stored when nothing was read\n"
      "8:  movl %[from], %k[got]\n"
      "9:\n"
      : [trouble] "+r" (trouble), [got] "=&r" (got) : [from] "m" (*from), [error] "i" (UNREADABLE) : "cc");
  *to = got;
  return trouble;
}

/* 4. two versions of a few instructions, the second in a section of its own; the first one's place is as long as the longer of them */
struct other_way { int here, there; unsigned char here_long, there_long; unsigned short why; };
#define EITHER(first, second, why) \
  "    .section spare_ways, \"ax\", @progbits\n" \
  "2:  " second "\n" \
  "3:\n" \
  "    .previous\n" \
  "4:  " first "\n" \
  "5:\n" \
  "    .skip ((3b - 2b) - (5b - 4b)) & ((3b - 2b) > (5b - 4b)), 0x90  # an assembler's true is all ones\n" \
  "6:\n" \
  "    .section other_ways, \"a\", @progbits\n" \
  "7:  .long 4b - 7b, 2b - (7b + 4)\n" \
  "    .byte 6b - 4b, 3b - 2b\n" \
  "    .short " why "\n" \
  "    .previous\n"
int pick(int n) {
  int r;
  asm(EITHER("leal 1(%q[n]), %[r]", "imull $3, %[n], %[r]; addl $4000, %[r]", "11") : [r] "=&r" (r) : [n] "r" (n) : "cc");
  return r;
}
void stamp(int *paper) {
  asm(EITHER("", "movl $77, %[paper]", "%c[why]") : [paper] "+m" (*paper) : [why] "i" (12));
}

/* 5. a toll that is written over while the program runs: the row has the bridge's number and how far behind the row's start the toll's four
   bytes lie, the last of an instruction that writes to memory. What is left is read behind the row */
int crossed(int *purse) {
  int left;
  asm("    subl $0x01020304, %[purse]\n"
      "4:\n"
      "    .section tolls, \"a\", @progbits\n"
      "5:  .long %c[bridge], 4b - 5b - %c[wide]\n"
      "    .previous\n"
      "    movl %[purse], %[left]\n"
      : [purse] "+m" (*purse), [left] "=&r" (left) : [bridge] "i" (31), [wide] "i" (sizeof *purse) : "cc");
  return left;
}

/* 6. a function of this file named in a text, which gcc doesn't see, and called again through what points to it */
static __attribute__((__used__)) int weigh(int v) { return v * 3 - 1; }
static int (*scales)(int) = weigh;
#define ON_16(call) \
  "    movq %%rsp, %%r12\n" \
  "    subq $128, %%rsp                    # past what a leaf keeps below its stack\n" \
  "    andq $-16, %%rsp\n" \
  call \
  "    movq %%r12, %%rsp\n"
#define A_CALL "rcx", "rdx", "rsi", "r8", "r9", "r10", "r11", "r12", "memory", "cc"
int weighed(int v) {
  int once, twice, w = v;
  asm(ON_16("    call weigh\n") : "=a" (once), "+D" (w) : : A_CALL);
  asm(ON_16("8:  call *%[scales]\n"
            "    .section by_scales, \"a\", @progbits\n"
            "9:  .long 8b - 9b\n"
            "    .previous\n")
      : "=a" (twice), "+D" (v) : [scales] "m" (scales) : A_CALL);
  return once * 1000 + twice;
}

/* 7. locals that are immediates: two that nothing changes, one cut to its 8 bits; and two that may be, one assigned to and one handed away */
void step_to(int *, int);
int noted(int v) {
  int r;
  if (v >= 0) {
    __auto_type shifted = (5 << 7) + 3;
    unsigned char cut = 4660;
    asm("movl %1, %0; addl %2, %0" : "=&r" (r) : "i" (shifted), "i" (cut) : "cc");
  } else {
    int steps = 20, reach = 3000;
    if (v < -1)
      steps = 90;
    step_to(&reach, v);
    asm("movl %1, %0; subl %2, %0" : "=&r" (r) : "ri" (reach), "ri" (steps) : "cc");
  }
  return r;
}

/* 8. */

struct desk { long pad; int seats[4]; const char *name; };
static struct desk desk = { 7, { 11, 22, 33, 44 }, "front" };
struct desk open_desk = { 8, { 5, 6, 7, 8 }, "open" };
int seat(void) { int r; asm("movl %1, %0; addl %2, %0" : "=r" (r) : "m" (desk.seats[1]), "m" (open_desk.seats[3])); return r; }


/* written through what __builtin_choose_expr or _Generic chose: written */
int noted_by_choice(int v) {
  int r, one = 3, two = 50, three = 700;
  if (v < 0) { __builtin_choose_expr(1, one, 0) = 4; _Generic(v, int: two, default: 0)++; step_to(&__builtin_choose_expr(0, (void)0, three), v); }
  asm("movl %1, %0; addl %2, %0; addl %3, %0" : "=&r" (r) : "ri" (one), "ri" (two), "ri" (three));
  return r;
}
/* an operand chosen is the statement's as it stands alone: a memory operand's symbol, a noted local's constant, an address */
static int chosen_rows[3] = { 5, 60, 700 };
int chosen_operands(int v) {
  int r;
  const int step = 9;
  asm("movl %1, %0; addl %2, %0" : "=&r" (r) : "m" (__builtin_choose_expr(1, chosen_rows, (void)0)[1]), "i" (_Generic(0, int: step, default: v)));
  asm("addl %c1(%%rip), %0" : "+r" (__builtin_choose_expr(1, r, 0)) : "i" (&__builtin_choose_expr(0, v, chosen_rows[2])), "m" (chosen_rows[2]));
  return r + v;
}
