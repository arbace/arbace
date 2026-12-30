# (korc-1226) a Rust compiler's functions: calls to the core library's panics do not come back, known by name whatever the crate's hash; one whose name
# the tool does not know runs on into the next function, which is said
# objtool: --orc
	.text
	.p2align 4
	.type _RNvCsAAAAAAAAAAA_4unit6bounds,@function
_RNvCsAAAAAAAAAAA_4unit6bounds:
	push %rax
	cmp $3,%rdi
	jae 1f
	pop %rcx
	ret
1:	call _RNvNtCsBBBBBBBBBBB_4core9panicking18panic_bounds_check
	.size _RNvCsAAAAAAAAAAA_4unit6bounds,.-_RNvCsAAAAAAAAAAA_4unit6bounds
	.p2align 4
	.type _RNvCsAAAAAAAAAAA_4unit5equal,@function
_RNvCsAAAAAAAAAAA_4unit5equal:
	push %rax
	jne 1f
	pop %rcx
	ret
1:	call _RINvNtCsBBBBBBBBBBB_4core9panicking13assert_failedjjEB4_
	nop
	.size _RNvCsAAAAAAAAAAA_4unit5equal,.-_RNvCsAAAAAAAAAAA_4unit5equal
	.p2align 4
	.type _RNvCsAAAAAAAAAAA_4unit5times,@function
_RNvCsAAAAAAAAAAA_4unit5times:
	push %rax
	jo 1f
	pop %rcx
	ret
1:	call _RNvNtNtCsBBBBBBBBBBB_4core9panicking11panic_const24panic_const_mul_overflow
	.size _RNvCsAAAAAAAAAAA_4unit5times,.-_RNvCsAAAAAAAAAAA_4unit5times
	.p2align 4
	.type _RNvCsAAAAAAAAAAA_4unit7unwraps,@function
_RNvCsAAAAAAAAAAA_4unit7unwraps:
	push %rax
	je 1f
	pop %rcx
	ret
1:	call _RNvNtCsBBBBBBBBBBB_4core6option13unwrap_failed
	.size _RNvCsAAAAAAAAAAA_4unit7unwraps,.-_RNvCsAAAAAAAAAAA_4unit7unwraps
	.p2align 4
	.type _RNvCsAAAAAAAAAAA_4unit5calls,@function
_RNvCsAAAAAAAAAAA_4unit5calls:
	push %rax
	je 1f
	pop %rcx
	ret
1:	call _RNvCsAAAAAAAAAAA_4unit4null
	.size _RNvCsAAAAAAAAAAA_4unit5calls,.-_RNvCsAAAAAAAAAAA_4unit5calls
	.p2align 4
	.type _RNvCsAAAAAAAAAAA_4unit4null,@function
_RNvCsAAAAAAAAAAA_4unit4null:
	push %rax
	call _RNvNtCsBBBBBBBBBBB_4core9panicking9panic_fmt
	.size _RNvCsAAAAAAAAAAA_4unit4null,.-_RNvCsAAAAAAAAAAA_4unit4null
	.p2align 4
	.type _RNvCsAAAAAAAAAAA_4unit6others,@function
_RNvCsAAAAAAAAAAA_4unit6others:
	push %rax
	jmp 2f
1:	pop %rcx
	ret
2:	je 1b
	call _RNvNtCsBBBBBBBBBBB_4core4cell22panic_already_borrowed
	.size _RNvCsAAAAAAAAAAA_4unit6others,.-_RNvCsAAAAAAAAAAA_4unit6others
	.p2align 4
	.type _RNvCsAAAAAAAAAAA_4unit4last,@function
_RNvCsAAAAAAAAAAA_4unit4last:
	push %rax
	pop %rcx
	ret
	.size _RNvCsAAAAAAAAAAA_4unit4last,.-_RNvCsAAAAAAAAAAA_4unit4last
