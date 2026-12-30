	.text
own:	nop
	.globl done
done:	ret
	.section .places,"awo",@progbits,.text
	.quad own
	.quad done
	.section .init,"ax",@progbits
	nop
end:	ret
	.section .places,"awo",@progbits,.init
	.quad end
	.section .debug_ours,"",@progbits
	.quad done
	.section .late,"ax",@progbits
late:	ret
	.section .places,"awo",@progbits,.late
	.quad late
