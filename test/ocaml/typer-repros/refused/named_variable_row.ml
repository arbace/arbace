(* a row's name of the definition, met at two rows (TyVarEnv) *)
let f (x : [> `A ] as 'a) = let g (y : 'a) = (y, x) in (g (`B 1), g (`B "s"))
