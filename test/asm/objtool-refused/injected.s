# (guard-ways-1231) the list of functions a fault may be put into names one and takes no address: sealed, as the kernel's tool does it
# objtool: --ibt --link
# sealed: injected
	.text
	.globl injected
	.type injected,@function
injected: endbr64
	ret
	.size injected,.-injected
	.section _error_injection_whitelist,"aw"
	.quad injected
