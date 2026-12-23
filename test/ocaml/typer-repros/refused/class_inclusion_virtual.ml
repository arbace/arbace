(* a virtual class specified concrete (Includeclass.class_declarations) *)
module M : sig class c : object method m : int end end = struct class virtual c = object method virtual m : int end end
