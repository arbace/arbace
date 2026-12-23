(* a class type whose method has another type than its specification's (Includeclass.class_type_declarations) *)
module M : sig class type ct = object method m : string end end = struct class type ct = object method m : int end end
