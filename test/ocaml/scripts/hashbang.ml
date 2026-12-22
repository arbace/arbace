#!/usr/bin/env ocaml
#use "topfind"
#require "str"

(* a script, as topkg's pkg/pkg.ml *)
let () = print_endline (String.concat " " ["hash"; "bang"])
