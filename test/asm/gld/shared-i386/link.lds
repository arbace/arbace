/* An i386 object of one piece of memory, of two versions. Our own, for gld-check (EPL-1.0). */
OUTPUT_FORMAT("elf32-i386")
OUTPUT_ARCH(i386)
ENTRY(last)
PHDRS
{
  piece PT_LOAD FILEHDR PHDRS FLAGS(5);
  tables PT_DYNAMIC FLAGS(4);
  marks PT_NOTE FLAGS(4);
  unwind 0x6474e550 FLAGS(4);
  stack 0x6474e551 FLAGS(6);
}
SECTIONS
{
  PROVIDE_HIDDEN(front = . - 0x3000);
  . = SIZEOF_HEADERS;
  .gnu.hash : { *(.gnu.hash) } :piece
  .hash : { *(.hash) }
  .dynsym : { *(.dynsym) }
  .dynstr : { *(.dynstr) }
  .gnu.version_d : { *(.gnu.version_d) }
  .gnu.version : { *(.gnu.version) }
  .gnu.version_r : { *(.gnu.version_r) }
  .eh_frame_hdr : { *(.eh_frame_hdr) } :piece :unwind
  .eh_frame : { KEEP(*(.eh_frame)) } :piece
  .note : { *(.note.*) } :piece :marks
  /* a line for the functions a file has of its own, the next for those that several bring: breakpoints between */
  .text : { *(.text) . = ALIGN(32); *(.text.here.*) } :piece =0xcc
  .dynamic : { *(.dynamic) } :piece :tables
  /* what is written stands apart from what is told, the places last */
  .words : { *(.data) . = ALIGN(8); *(.rodata) } :piece
  .places : { *(.got) *(.got.plt) }
  .none : { *(.bss) }
}
VERSION
{
  OWN_2 { global: count; last; };
  OWN_1 { global: old_*; back; local: *; };
}
