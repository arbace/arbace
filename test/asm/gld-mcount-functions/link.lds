/* the tracer's table in .init.data, where the kernel's tool looks for it; the code in the upper half of the addresses */
PHDRS { all PT_LOAD FLAGS(7); }
SECTIONS {
  . = 0xffffffff81000000;
  .text : { *(.text) } :all
  .rodata : { *(.rodata) }
  . = ALIGN(8);
  .orc_unwind_ip : { *(.orc_unwind_ip) }
  .orc_unwind : { *(.orc_unwind) }
  . = ALIGN(8);
  __ex_table : { *(__ex_table) }
  . = ALIGN(8);
  .init.data : { *(.init.data) }
  .data : { *(.data) }
  /DISCARD/ : { *(.bss) *(.note.*) }
}
