# dropped-words-2-1224, main's word of 2026-12-24 against gas 2.45.1 and llvm-mc 23: a symbol `.equiv` defined is not defined
# again by `.set`, `.equ` or `=`; `.equiv` with no value and one that uses its own symbol are refused by name. `.comm` then
# `.equiv` of the same name is taken, as llvm-mc takes it (gas refuses). The diagnostics derived by hand, not recorded.
	.data
	.equiv c, 5
	.byte c
	.comm d, 4
	.equiv d, 1
	.equiv a, 1
	.set a, 2
	.equiv b, 1
	b = 2
	.equiv e, 1
	.equ e, 2
	.equiv f
	.equiv g, g
	.equiv h, k
	.set k, h+1
