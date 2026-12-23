(* a class whose specification hides a public method (Ctype.match_class_sig_shape) *)
module M : sig class c : object method m : int end end = struct class c = object method m = 1 method n = 2 end end
