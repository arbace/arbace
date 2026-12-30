# defines names of several kinds, asks for others
.text
.globl first, second
first: ret
second: ret
.weak feeble, asked
feeble: ret
.quad asked, wanted
.comm shared,8,8
.globl number
.set number, 7
mine: .byte 0
