/* refused: an output section named like one of the link's own, with bytes of the script alone */
PHDRS { all PT_LOAD FLAGS(7); dyn 2; }
SECTIONS {
  . = 0x10000;
  .text : { *(.text) } :all
  .eh_frame : { BYTE(1) }
  .data : { *(.data) *(.hash) *(.gnu.hash) *(.dynsym) *(.dynstr) }
  .dynamic : { *(.dynamic) } :all :dyn
  /DISCARD/ : { *(.extra) *(.bss) *(.note.*) }
}
