type t = < m : int; m : int >
let f (x : t) = x#m
let () = print_int (f (object method m = 3 end))
