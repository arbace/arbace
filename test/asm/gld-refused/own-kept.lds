/* refused: KEEP of an own section of the link's that stays empty, whose room follows no rule we know */
PHDRS { all PT_LOAD FLAGS(7); dyn 2; }
SECTIONS {
  . = 0x10000;
  .text : { *(.text) } :all
  .kept : { KEEP(*(.plt)) }
  .data : { *(.data) *(.hash) *(.gnu.hash) *(.dynsym) *(.dynstr) }
  .dynamic : { *(.dynamic) } :all :dyn
  /DISCARD/ : { *(.extra) *(.bss) *(.note.*) }
}
