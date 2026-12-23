(* a class whose argument has another type than its specification's (Ctype.match_class_types) *)
module M : sig class c : int -> object method m : int end end = struct class c (x : string) = object method m = 1 end end
