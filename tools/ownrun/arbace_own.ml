(* The unit bin/arbace links before a person's OCaml file: the exception an error of another file's language is in OCaml, of its
   language, its text and the error itself (doc/core/OWN-FILES-SURVEY.md, section 7). *)
exception Foreign of string * string * Obj.t

let () =
  Callback.register "arbace.foreign" (Foreign ("", "", Obj.repr 0));
  Printexc.register_printer (function Foreign (_, text, _) -> Some text | _ -> None)
