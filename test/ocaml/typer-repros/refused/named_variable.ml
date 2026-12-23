(* a named variable of the definition, met at two types (Typetexp.TyVarEnv) *)
let f (x : 'a) = let g (y : 'a) = x in (g 1, g "s")
