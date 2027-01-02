# CRS23 row 36 (doc/core/SPEC.md §44.11), the review's F4: clone without CLONE_SETTLS (musl's flags but that one and CLONE_DETACHED, which Linux ignores: 0x350f00) after the parent set
# TPIDR_EL0 to its own block: Linux leaves the child the parent's thread pointer. The child stores what it reads; the parent joins on ctid and
# compares. "ok", 0; else 5.
# exit: 0
# stdout: "ok\n"
	.text
	.globl	_start
_start:	adrp	x3, tlsblk
	add	x3, x3, :lo12:tlsblk
	msr	tpidr_el0, x3
	mov	x0, #0x0f00
	movk	x0, #0x35, lsl #16
	adrp	x1, stktop
	add	x1, x1, :lo12:stktop
	adrp	x2, ptid
	add	x2, x2, :lo12:ptid
	mov	x3, #0x40
	adrp	x4, ctid
	add	x4, x4, :lo12:ctid
	mov	w9, #1
	str	w9, [x4]
	mov	x8, #220
	svc	#0
	cbz	x0, child
join:	adrp	x0, ctid
	add	x0, x0, :lo12:ctid
	ldr	w2, [x0]
	cbz	w2, 9f
	mov	x1, #0
	mov	x3, #0
	mov	x8, #98
	svc	#0
	b	join
9:	adrp	x9, seen
	ldr	x10, [x9, :lo12:seen]
	adrp	x11, tlsblk
	add	x11, x11, :lo12:tlsblk
	cmp	x10, x11
	b.ne	bad
	mov	x0, #1
	adrp	x1, okmsg
	add	x1, x1, :lo12:okmsg
	mov	x2, #3
	mov	x8, #64
	svc	#0
	mov	x0, #0
	mov	x8, #94
	svc	#0
bad:	mov	x0, #5
	mov	x8, #94
	svc	#0
child:	mrs	x10, tpidr_el0
	adrp	x9, seen
	str	x10, [x9, :lo12:seen]
	mov	x0, #0
	mov	x8, #93
	svc	#0
	.data
	.p2align	3
ptid:	.dword	0
ctid:	.dword	0
seen:	.dword	0
tlsblk:	.dword	0, 0
okmsg:	.ascii	"ok\n"
	.bss
	.p2align	4
stk:	.zero	16384
stktop:
