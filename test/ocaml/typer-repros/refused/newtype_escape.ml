(* a locally abstract type that leaves its scope into a reference (Ctype.update_level's Escape) *)
let r = ref None let f (type a) (x : a) = r := Some x
