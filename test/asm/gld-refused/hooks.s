# asks for the end of a section by the name ld gives it
	.weak	__stop_hooks
	.section hooks, "aw"
	.quad	__stop_hooks
