#!/bin/sh
exec ocaml "$0" "$@"
!#
let x = 1;;
let () = Printf.printf "%d\n" x;;
