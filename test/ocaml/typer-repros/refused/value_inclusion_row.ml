(* a value whose row has a tag its specification's has not (Ctype.moregen_row) *)
module M : sig val f : [> `A ] -> int end = struct let f (x : [> `A | `B ]) = 1 end
