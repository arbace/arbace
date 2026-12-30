rep movsw
lock incw (%rax)
rep stosl %eax,%es:(%edi)
rep movsw %fs:(%rsi),%es:(%rdi)
lock addw $1,%fs:(%eax)
xacquire lock incw (%rax)
cs rep movsw
data16 rep movsb
popcntw %fs:(%eax),%ax
movq %fs:(%eax),%xmm0
pshufb %gs:(%eax),%xmm8
repne scasw
fs movsw
rep cs movsb
addr32 rep movsw
lock; incw (%rax)
rep; nop
rep ret
notrack jmp *(%eax)
fs cmpxchg16b (%rax)
# each two kinds of prefix, in both orders
fs addr32 movsb
addr32 fs movsb
fs data16 movsb
data16 fs movsb
fs rep movsb
rep fs movsb
fs lock incl (%rax)
lock fs incl (%rax)
addr32 data16 movsb
data16 addr32 movsb
addr32 rep movsb
rep addr32 movsb
data16 rep movsb
rep data16 movsb
data16 lock incl (%rax)
lock data16 incl (%rax)
lock data16 fs incl (%eax)
fs data16 lock incl (%eax)
lock incl %fs:(%eax)
xrelease lock fs incl (%eax)
fs lock xrelease incl (%eax)
rep data16 addr32 fs movsb
