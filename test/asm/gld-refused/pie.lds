/* refused with absolute.s: an address the loader would have to correct */
SECTIONS {
  . = 0;
  .text : { *(.text) }
  .data : { *(.data) }
  /DISCARD/ : { *(.extra) *(.bss) *(.note.*) *(.dynamic) *(.dynsym) *(.dynstr) *(.hash) *(.gnu.hash) }
}
