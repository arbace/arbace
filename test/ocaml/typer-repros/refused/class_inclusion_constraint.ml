(* a class whose parameter's constraint is not its specification's (Ctype.match_class_declarations) *)
module M : sig class ['a] c : 'a -> object constraint 'a = [> `A ] method get : 'a end end = struct class ['a] c (x : 'a) = object constraint 'a = [> `B ] method get = x end end
