/* links: each by a pattern of its own */
PHDRS { all PT_LOAD FLAGS(7); dyn 2; }
SECTIONS {
  . = 0x10000;
  .text : { *(.text) } :all
  .data : { *(.data) *(.hash) *(.gnu.hash) *(.dynsym) *(.dynstr) }
  .dynamic : { *(.dynamic) } :all :dyn
  /DISCARD/ : { *(.extra) *(.bss) *(.note.*) }
}
