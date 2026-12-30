/* refused: an output section that begins with an own empty one of the link's has its type */
PHDRS { all PT_LOAD FLAGS(7); dyn 2; }
SECTIONS {
  . = 0x10000;
  .text : { *(.text) } :all
  .first : { *(.gnu.version) BYTE(1) }
  .data : { *(.data) *(.hash) *(.gnu.hash) *(.dynsym) *(.dynstr) }
  .dynamic : { *(.dynamic) } :all :dyn
  /DISCARD/ : { *(.extra) *(.bss) *(.note.*) }
}
