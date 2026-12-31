/* Our own writing (lm-goto-1231): GNU's `goto *` as a small language's machine has it: a table of 256 labels indexed by a byte, most of them one label, in the section that a kernel
 * gives such a table; the jump in a loop, values alive across it; a second machine in the unit, whose labels and table are its own, with a jump at the end of each step.
 * nobj-regs: loop
 * nobj-regs: body
 * nobj-with: --place
 * nobj-section-amd64: .data.rel.ro.c_jump_table WA
 * nobj-mutant: label-next
 * nobj-mutant: goto-no-targets
 * nobj-mutant: goto-loop
 * nobj-mutant-arm64: label-next
 * nobj-mutant-arm64: goto-no-targets
 * nobj-mutant-arm64: goto-loop
 */
typedef unsigned char u8;
typedef unsigned long word;
#ifdef __x86_64__
#define ways __attribute__((section(".data.rel.ro.c_jump_table")))
#else
#define ways
#endif
/* a pocket reckoner: a line of letters, digits push, the letters work on a stack; '(' N ')' goes round N times */
long reckon(const u8 *at, long first, word *steps)
{
	static const void *const way[256] ways = {
		[0 ... 255] = &&strange, ['0' ... '9'] = &&digit, ['+'] = &&add, ['-'] = &&less, ['*'] = &&times, [' '] = &&next, ['d'] = &&twice, ['x'] = &&swap,
		['('] = &&open, [')'] = &&shut, [0] = &&done, ['~'] = &&turn,
	};
	long stack[8], rounds[4], t; const u8 *back[4]; int top = 0, deep = 0; word n = 0;
	stack[0] = first;
	for (;;) {
		n++;
		goto *way[*at++];
digit:		stack[++top] = at[-1] - '0'; continue;
add:		top--; stack[top] += stack[top + 1]; continue;
less:		top--; stack[top] -= stack[top + 1]; continue;
times:		top--; stack[top] *= stack[top + 1]; continue;
twice:		stack[top + 1] = stack[top]; top++; continue;
swap:		t = stack[top]; stack[top] = stack[top - 1]; stack[top - 1] = t; continue;
turn:		stack[top] = ~stack[top];
next:		continue;
open:		rounds[deep] = stack[top--]; back[deep++] = at; continue;
shut:		if (--rounds[deep - 1] > 0) at = back[deep - 1]; else deep--;
		continue;
	}
done:	*steps = n; return stack[top];
strange: *steps = n; return -1000 - at[-1];
}
/* the walker: each step ends in a jump of its own, no loop of C's around them; a table of 8 */
word walker(word path, word here, word left)
{
	static const void *const go[8] ways = { &&north, &&south, &&east, &&west, &&rest, &&rest, &&home, &&home };
	word seen = here;
#define STEP do { if (!left--) goto home; word k = path & 7; path = path >> 3 | path << 61; goto *go[k]; } while (0)
	STEP;
north:	here += 0x10000; seen = seen * 31 + here; STEP;
south:	here -= 0x10000; seen = seen * 31 + here; STEP;
east:	here += 1; seen = seen * 31 + here; STEP;
west:	here -= 1; seen = seen * 31 + here; STEP;
rest:	seen ^= left; STEP;
home:	return seen ^ here;
}
