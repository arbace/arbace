SECTIONS
{
  code : { code_begin = .; *(warm.*) }
  fixed : { still_begin = .; *(still) }
  . = ALIGN((1 << 8)) + 12;
  empty : ALIGN(512) { *(nowhere) }
  rows : { rows_begin = .; *(row.first) . = ALIGN(16); rows_big = .; *(SORT_BY_ALIGNMENT(row.*)) . = ALIGN(48); rows_end = .; }
  mark : ALIGN(1024) { mark_here = .; }
  room : { *(room.*) room_end = .; }
  . = . + 40;
  late : { late_begin = .; *(late) }
}
