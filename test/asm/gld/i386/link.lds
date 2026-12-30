/* A small i386 image from address 0 on. Our own, for gld-check (EPL-1.0). */
OUTPUT_FORMAT("elf32-i386")
OUTPUT_ARCH(i386)
ENTRY(_start)

seg = 0x2f800;                      /* asked for in 4 bytes */
low = 0x5d;                         /* in 2 and in 1 */

SECTIONS
{
  . = 0;
  .strings : { *(.rodata .rodata.*) }
  .words ALIGN(16) : { *(.data .data.*) }

  . = ALIGN(4096);
  .code : {
    *(.text32)
    *(.text)
    . = ALIGN(4);
    LONG(0x26122026)                /* the end of the code */
  }

  .zeros : { *(.bss .bss.*) }
  .behind : { *(.after) }
  image_ends = .;

  /DISCARD/ : { *(.notes_two) }
}
