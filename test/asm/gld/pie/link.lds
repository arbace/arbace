/* A program at address 0 that nothing loads by its tables: they are left out, though -pie makes the linker produce them. Our own, for gld-check (EPL-1.0). */
ENTRY(_start)

SECTIONS
{
  . = 0;
  .code : {
    code_begins = .;
    *(.head.text)
    *(.text .text.*)
  }
  . = ALIGN(128);
  .fixed : { *(.rodata .rodata.*) }
  .data ALIGN(64) : {
    *(.data .data.*)
    . = ALIGN(8) + 24;              /* room for three numbers, 0 */
  }
  .bss : { *(.bss .bss.*) *(COMMON) }
  image_ends = .;

  /DISCARD/ : {
    *(.interp .dynamic .dynsym .dynstr .hash .gnu.hash .gnu.version*)
    *(.note .note.*)
    *(.eh_frame)
  }
}
