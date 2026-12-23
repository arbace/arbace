(* a class whose method has another type than its specification's (Ctype.equal_clsig) *)
module M : sig class c : object method m : int end end = struct class c = object method m = "a" end end
