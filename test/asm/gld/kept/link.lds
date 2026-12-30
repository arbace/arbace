/* Our own, for gld-check (EPL-1.0). */
SECTIONS {
 . = 0x200001;
 .text : { *(.text) }
 .v0 : { KEEP(*(.nobody)) }
 .v1 : { KEEP(*(.void)) }
 .v2 : { *(.void2) }
 .v3 : { v3 = .; KEEP(*(.void3)) }
 .data : { *(.data) }
 .v4 : { KEEP(*(.data)) }
 .bss : { *(.bss) }
 .v5 : ALIGN(32) { KEEP(*(.void5)) }
 .more : { *(.more) }
 .aside 0 : { *(.aside) }
 /DISCARD/ : { *(.note.*) }
}
