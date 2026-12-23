(* a named variable of a class, met at two types in a method's let (TyVarEnv) *)
class c = object method m = let f (x : 'a) = x in (f 1, f "s") end
