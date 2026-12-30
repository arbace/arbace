SECTIONS
{
  . = 0xffffffff80001000;
  .text : { *(.text) }
  .data : { *(.data) }
  .orc_unwind_ip : { *(.orc_unwind_ip) }
  .orc_unwind : { *(.orc_unwind) }
  .odd : { *(.odd) }
  .plain 0 : { *(.plain) }
  .debug_ours 0 : { *(.debug_ours) }
}
