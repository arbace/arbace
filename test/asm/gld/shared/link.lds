/* A shared object that is one piece of memory, read and run and never written: its code first, then what unwinds it, what it says of itself, its data, and
   the linker's tables last. Our own, for gld-check (EPL-1.0). */
PHDRS
{
  piece PT_LOAD FILEHDR PHDRS FLAGS(5);
  tables PT_DYNAMIC FLAGS(4);
  marks PT_NOTE FLAGS(4);
  own 0x60261226 FLAGS(4);          /* a type of our own */
  unwind 0x6474e550 FLAGS(4);       /* the frames' index */
  stack 0x6474e551 FLAGS(6);        /* nothing lies in it */
}

SECTIONS
{
  /* pages that whoever loads the object puts in front of it */
  PROVIDE_HIDDEN(shared_page = . - 5 * 4096);
  PROVIDE_HIDDEN(spare_page = . - 2 * 4096);
  shared_middle = shared_page + 0x800;

  . = SIZEOF_HEADERS;

  .text : ALIGN(32) { *(.text .text.*) } :piece =0x0f0b660b

  .eh_frame : { KEEP(*(.eh_frame)) KEEP(*(.eh_frame.*)) }
  .eh_frame_hdr : { *(.eh_frame_hdr) } :piece :unwind

  .note.gnu.property : { *(.note.gnu.property) } :piece
  .note : { *(.note.*) } :piece :marks :own

  .rodata : { *(.rodata*) *(.data*) *(.got.plt) *(.got) *(.bss*) *(COMMON) } :piece

  .gnu.hash : { *(.gnu.hash) }
  .hash : { *(.hash) }
  .gnu.version_d : { *(.gnu.version_d) }
  .gnu.version : { *(.gnu.version) }
  .gnu.version_r : { *(.gnu.version_r) }
  .dynamic : { *(.dynamic) } :piece :tables
  .dynsym : { *(.dynsym) } :piece
  .dynstr : { *(.dynstr) }
}

VERSION
{
  OWN_2026 {
    global: lib_*; open; close; read;
    local: *;
  };
}
