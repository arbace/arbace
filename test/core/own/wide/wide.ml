external far : int -> int = "far"
let () = print_int (far 1); print_newline ();
  try print_int (far 4) with e -> print_endline (Printexc.to_string e)
