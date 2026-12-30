/* A shared object of one piece without frames, whose script keeps them. Our own, for gld-check (EPL-1.0). */
PHDRS
{
  whole PT_LOAD FILEHDR PHDRS FLAGS(5);
  dyn 2 FLAGS(4);
}

SECTIONS
{
  . = SIZEOF_HEADERS;
  .dynstr : { *(.dynstr) } :whole
  .dynsym : { *(.dynsym) }
  .hash : { *(.hash) }
  .gnu.hash : { *(.gnu.hash) }
  .dynamic : { *(.dynamic) } :whole :dyn
  .data : { *(.got*) *(.data .data.*) *(.bss .bss.*) *(.rodata .rodata.*) } :whole
  .text : ALIGN(16) { *(.text*) } =0xf4ebfdcc
  .eh_frame : { KEEP(*(.eh_frame)) }
  /DISCARD/ : { *(.note.gnu.property) }
}
