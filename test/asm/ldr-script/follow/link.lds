/* the last code before the rest of it */
SECTIONS {
 .setup 0 : { *(.setup) }
 .text 0 : { *(.text) *(.text.last) }
 .data 0 : { *(.data) }
 .bss 0 : { *(.bss) }
 .rodata 0 : { *(.rodata) }
 .marks 0 : { *(.marks) }
}
