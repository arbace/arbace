# (kasm-1226) the padding of a 32-bit object's code: 32-bit, 16-bit and 64-bit
# gas: --32
.text
.code32
.fill 62,1,0xcc
ret
.balign 64
.fill 61,1,0xcc
ret
.balign 64
.fill 60,1,0xcc
ret
.balign 64
.fill 59,1,0xcc
ret
.balign 64
.fill 58,1,0xcc
ret
.balign 64
.fill 57,1,0xcc
ret
.balign 64
.fill 56,1,0xcc
ret
.balign 64
.fill 55,1,0xcc
ret
.balign 64
.fill 54,1,0xcc
ret
.balign 64
.fill 53,1,0xcc
ret
.balign 64
.fill 52,1,0xcc
ret
.balign 64
.fill 51,1,0xcc
ret
.balign 64
.fill 50,1,0xcc
ret
.balign 64
.fill 49,1,0xcc
ret
.balign 64
.fill 48,1,0xcc
ret
.balign 64
.fill 47,1,0xcc
ret
.balign 64
.fill 46,1,0xcc
ret
.balign 64
.fill 45,1,0xcc
ret
.balign 64
.fill 44,1,0xcc
ret
.balign 64
.fill 43,1,0xcc
ret
.balign 64
.fill 42,1,0xcc
ret
.balign 64
.fill 41,1,0xcc
ret
.balign 64
.fill 40,1,0xcc
ret
.balign 64
.fill 39,1,0xcc
ret
.balign 64
.fill 38,1,0xcc
ret
.balign 64
.fill 37,1,0xcc
ret
.balign 64
.fill 36,1,0xcc
ret
.balign 64
.fill 35,1,0xcc
ret
.balign 64
.fill 34,1,0xcc
ret
.balign 64
.fill 3,1,0xcc
ret
.balign 64
ret
.byte 1
.balign 16
.code16
.fill 62,1,0xcc
ret
.balign 64
.fill 61,1,0xcc
ret
.balign 64
.fill 60,1,0xcc
ret
.balign 64
.fill 59,1,0xcc
ret
.balign 64
.fill 58,1,0xcc
ret
.balign 64
.fill 57,1,0xcc
ret
.balign 64
.fill 56,1,0xcc
ret
.balign 64
.fill 55,1,0xcc
ret
.balign 64
.fill 54,1,0xcc
ret
.balign 64
.fill 53,1,0xcc
ret
.balign 64
.fill 52,1,0xcc
ret
.balign 64
.fill 51,1,0xcc
ret
.balign 64
.fill 50,1,0xcc
ret
.balign 64
.fill 49,1,0xcc
ret
.balign 64
.fill 48,1,0xcc
ret
.balign 64
.fill 47,1,0xcc
ret
.balign 64
.fill 46,1,0xcc
ret
.balign 64
.fill 45,1,0xcc
ret
.balign 64
.fill 44,1,0xcc
ret
.balign 64
.fill 43,1,0xcc
ret
.balign 64
.fill 42,1,0xcc
ret
.balign 64
.fill 41,1,0xcc
ret
.balign 64
.fill 40,1,0xcc
ret
.balign 64
.fill 39,1,0xcc
ret
.balign 64
.fill 38,1,0xcc
ret
.balign 64
.fill 37,1,0xcc
ret
.balign 64
.fill 36,1,0xcc
ret
.balign 64
.fill 35,1,0xcc
ret
.balign 64
.fill 34,1,0xcc
ret
.balign 64
.fill 3,1,0xcc
ret
.balign 64
ret
.byte 1
.balign 16
.code64
.fill 62,1,0xcc
ret
.balign 64
.fill 61,1,0xcc
ret
.balign 64
.fill 60,1,0xcc
ret
.balign 64
.fill 59,1,0xcc
ret
.balign 64
.fill 58,1,0xcc
ret
.balign 64
.fill 57,1,0xcc
ret
.balign 64
.fill 56,1,0xcc
ret
.balign 64
.fill 55,1,0xcc
ret
.balign 64
.fill 54,1,0xcc
ret
.balign 64
.fill 53,1,0xcc
ret
.balign 64
.fill 52,1,0xcc
ret
.balign 64
.fill 51,1,0xcc
ret
.balign 64
.fill 50,1,0xcc
ret
.balign 64
.fill 49,1,0xcc
ret
.balign 64
.fill 48,1,0xcc
ret
.balign 64
.fill 47,1,0xcc
ret
.balign 64
.fill 46,1,0xcc
ret
.balign 64
.fill 45,1,0xcc
ret
.balign 64
.fill 44,1,0xcc
ret
.balign 64
.fill 43,1,0xcc
ret
.balign 64
.fill 42,1,0xcc
ret
.balign 64
.fill 41,1,0xcc
ret
.balign 64
.fill 40,1,0xcc
ret
.balign 64
.fill 39,1,0xcc
ret
.balign 64
.fill 38,1,0xcc
ret
.balign 64
.fill 37,1,0xcc
ret
.balign 64
.fill 36,1,0xcc
ret
.balign 64
.fill 35,1,0xcc
ret
.balign 64
.fill 34,1,0xcc
ret
.balign 64
.fill 3,1,0xcc
ret
.balign 64
ret
.byte 1
.balign 16
