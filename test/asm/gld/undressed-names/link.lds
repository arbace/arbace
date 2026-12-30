/* Our own, for gld-check (EPL-1.0). */
SECTIONS
{
  . = 0x200000;
  .text : { *(.text) }
  .zdebug_like 0 : { *(.zdebug_like) }
  .debug_like 0 : { *(.debug_like) }
  .gdb_index 0 : { *(.gdb_index) }
  .line 0 : { *(.line) }
  .stab 0 : { *(.stab) }
  .lined 0 : { *(.lined) }
  .kept 0 : { *(.kept) }
  /DISCARD/ : { *(.data) *(.bss) *(.note.*) }
}
