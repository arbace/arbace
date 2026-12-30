/* One piece of memory, read and run and never written: its code first, the linker's tables behind it, and two of its own kinds of data. */
PHDRS
{
  piece PT_LOAD FILEHDR PHDRS FLAGS(5);
  tables PT_DYNAMIC FLAGS(4);
  marks PT_NOTE FLAGS(4);
}
SECTIONS
{
  PROVIDE(shared_page = . - 5 * 4096);
  PROVIDE(spare_page = shared_page + 3 * 4096);
  . = SIZEOF_HEADERS;
  .text : ALIGN(64) { *(.text) } :piece =0x1f2003d5
  .note : { *(.note.own .note.gnu.build-id) } :piece :marks
  .places : { *(.places) } :piece
  .hash : { *(.hash) }
  .gnu.hash : { *(.gnu.hash) }
  .gnu.version_d : { *(.gnu.version_d) }
  .gnu.version : { *(.gnu.version) }
  .dynsym : { *(.dynsym) }
  .dynstr : { *(.dynstr) }
  .dynamic : { *(.dynamic) } :piece :tables
  .rela.dyn : { *(.rela.*) } :piece
  .rodata : { *(.rodata) *(.got) *(.got.plt) *(.plt) }
  behind = .;
  /DISCARD/ : { *(.data) *(.bss) *(.note.gnu.property) }
}
VERSION
{
  OWN_2026 { global: lib_*; open; local: *; };
}
own_way_in = lib_open;
