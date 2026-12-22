#!/bin/sh
exec ocaml "$0" "$@" # the toplevel skips these three lines, café included
!#
let x = 1;;
let () = Printf.printf "%d\n" x;;
