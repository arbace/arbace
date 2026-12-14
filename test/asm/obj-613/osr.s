# Review 613's F4: a SHF_GNU_RETAIN section marks the GNU ABI (EI_OSABI 3), in the object and in the static executable.
.section .text.keep,"axR"
.globl _start
_start: ret
