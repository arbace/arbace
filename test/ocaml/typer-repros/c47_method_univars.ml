(* 2026-12-23: a class type's method, its variables that are not the class's universal (Typetexp.transl_simple_type_univars) *)
module T1 = struct
class type t = object method m : _ -> int method n : < x : int; .. > -> int method k : 'b -> 'b end let f (o : t) = (o#m 1, o#m "a", o#n (object method x = 1 method y = 2 end), o#k 1, o#k "a")
end
module T2 = struct
class type ['a] t = object method m : 'a -> 'a method k : [> `A of 'a ] -> int end let f (o : int t) = o#m 1 + o#k (`A 1) + o#k `B
end
module T3 = struct
class type t = object method m : 'b -> 'b constraint 'b = int end let f (o : t) = o#m 1
end
module T4 = struct
class type t = object method m : [ `A | `B ] -> int method l : int list -> unit end class c : t = object method m = function `A -> 1 | `B -> 2 method l = List.iter ignore end let z = (new c)#m `A
end
module T5 = struct
class c : object method m : [< `A | `B ] -> int end = object method m : 'a. ([< `A | `B ] as 'a) -> int = function `A -> 1 | `B -> 2 end let z = (new c)#m `A + (new c)#m `B
end
