# (kasm-1226) the padding of code: the shorter NOP before the longest ones, a jump over many, a leading NOP after data
.text
.fill 126,1,0xcc
int3
.balign 128
.fill 125,1,0xcc
ret
.balign 128
.fill 124,1,0xcc
int3
.balign 128
.fill 123,1,0xcc
ret
.balign 128
.fill 122,1,0xcc
int3
.balign 128
.fill 121,1,0xcc
ret
.balign 128
.fill 120,1,0xcc
int3
.balign 128
.fill 119,1,0xcc
ret
.balign 128
.fill 118,1,0xcc
int3
.balign 128
.fill 117,1,0xcc
ret
.balign 128
.fill 116,1,0xcc
int3
.balign 128
.fill 115,1,0xcc
ret
.balign 128
.fill 114,1,0xcc
int3
.balign 128
.fill 113,1,0xcc
ret
.balign 128
.fill 112,1,0xcc
int3
.balign 128
.fill 111,1,0xcc
ret
.balign 128
.fill 110,1,0xcc
int3
.balign 128
.fill 109,1,0xcc
ret
.balign 128
.fill 108,1,0xcc
int3
.balign 128
.fill 107,1,0xcc
ret
.balign 128
.fill 106,1,0xcc
int3
.balign 128
.fill 105,1,0xcc
ret
.balign 128
.fill 104,1,0xcc
int3
.balign 128
.fill 103,1,0xcc
ret
.balign 128
.fill 102,1,0xcc
int3
.balign 128
.fill 101,1,0xcc
ret
.balign 128
.fill 100,1,0xcc
int3
.balign 128
.fill 99,1,0xcc
ret
.balign 128
.fill 98,1,0xcc
int3
.balign 128
.fill 97,1,0xcc
ret
.balign 128
.fill 96,1,0xcc
int3
.balign 128
.fill 95,1,0xcc
ret
.balign 128
.fill 94,1,0xcc
int3
.balign 128
.fill 41,1,0xcc
ret
.balign 128
.fill 40,1,0xcc
int3
.balign 128
.fill 39,1,0xcc
ret
.balign 128
.fill 38,1,0xcc
int3
.balign 128
.fill 7,1,0xcc
ret
.balign 128
.fill 0,1,0xcc
int3
.balign 128
# after data, a string, a lone prefix, a fill, nothing
ret
.byte 0xe8
.balign 16
ret
.long 1,2
.balign 16
ret
.ascii "ab"
.balign 16
ret
lock
.balign 16
ret
.skip 3
.balign 16
ret
.skip 0
.balign 16
.byte 1
.balign 1
ret
.balign 16
ret
.balign 16,0x90
ret
.balign 16,0xcc
ret
.balign 16,0
ret
ret
.balign 32,,7
ret
.balign 32,,40
ret
.p2align 4,,10
ret
.p2align 4,0x90,3
ret
nop
.align 8
.uleb128 5
.balign 16
.Lx: ret
.uleb128 .Ly-.Lx
.Ly: .balign 16
ret
.data
.byte 1
.balign 8
.byte 2
.text
.balign 16
.section .d,"a"
.byte 1
.balign 8
.section .o,"ax"
.balign 16
ret
.balign 16
.subsection 1
ret
.balign 16
.byte 1
.previous
ret
.balign 16
.org 0x40
ret
.balign 16
