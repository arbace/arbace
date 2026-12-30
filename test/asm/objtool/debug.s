# (korc-1226) debugging information beside the passes: its relocations are carried over as bytes, each to its own symbol, whose number changes when symbols come before it. An
# address that only debugging information has isn't taken (`quiet`); nor is one in a loaded section whose name begins as theirs do (`near`): the kernel's tool goes by the name
# objtool: --hacks=jump_label --static-call --ibt --prefix=16 --orc --link
	.text
	.balign 16
	.skip 16,0x90
	.globl later
	.type later,@function
later:
	endbr64
	push %rbp
	mov %rsp,%rbp
	call __SCT__asked
	call elsewhere
	pop %rbp
	ret
	.size later,.-later
	.balign 16
	.skip 16,0x90
	.type near,@function
near:
	endbr64
	call __SCT__asked
	ret
.Lnear_end:
	.size near,.-near
	.balign 16
	.skip 16,0x90
	.type quiet,@function
quiet:
	endbr64
	ret
	.size quiet,.-quiet
	.section __patchable_function_entries,"awo",@progbits,.text
	.quad later-16
	.quad near-16
	.quad quiet-16
	.section .debug_str,"MS",@progbits,1
.Ls0:	.string "a text"
.Ls1:	.string "another one"
	.section .debug_abbrev,"",@progbits
.La0:	.byte 1,17,0,0,0
	# relocations of every kind such a section has: of a section, a local name, a global one, one from elsewhere, the weak and the absolute; 4 bytes and 8
	.section .debug_info,"",@progbits
	.long .La0
	.long .Ls0
	.long .Ls1+2
	.quad near
	.section .debug_aranges,"",@progbits
	.quad quiet
	.quad later
	.quad later+7
	.section .debug_addr,"",@progbits
	.quad elsewhere
	.quad maybe
	.weak maybe
	.long .debug_abbrev
	.quad .Lnear_end
	.section .debug_loclists,"",@progbits
	.quad table
	.section .debug_rnglists,"",@progbits
	.quad .Lnear_end-1
	.long .debug_info+8
	# a name like theirs, but loaded
	.section .debug_loaded,"a",@progbits
	.quad near
	.long later-.
	.data
	.balign 8
table:	.quad later
	.quad __SCK__asked
