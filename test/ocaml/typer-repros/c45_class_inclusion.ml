(* 2026-12-23: classes included in their specification (Includeclass, Ctype.match_class_declarations); a class seen as a class type and as a type, a row universal in a method, refused before *)
module T1 = struct
module M : sig class c : object method m : int end end = struct class c = object method m = 1 method private n = 2 end end let z = (new M.c)#m
end
module T2 = struct
module M : sig class c : object val x : int method m : int end end = struct class c = object val x = 1 val y = 2 method m = x + y end end class d = object inherit M.c method k = x end
end
module T3 = struct
module M : sig class ['a] c : 'a -> object method m : 'a end end = struct class ['a] c (x : 'a) = object method m = x end end let z = (new M.c 1)#m + 1
end
module T4 = struct
module M : sig class ['a, 'b] c : 'a -> 'b -> object method m : 'a end end = struct class ['a, 'b] c (x : 'a) (y : 'b) = object method m = x method private k = y end end
end
module T5 = struct
module M : sig class virtual c : object method virtual m : int end end = struct class c = object method m = 1 end end
end
module T6 = struct
module M : sig type t class c : t -> object method m : t end val v : t end = struct type t = int class c x = object method m : int = x end let v = 1 end let z = (new M.c M.v)#m
end
module T7 = struct
module M : sig class type ct = object method m : int end class c : ct end = struct class type ct = object method m : int end class c = object method m = 1 end end let z : M.ct = new M.c
end
module T8 = struct
module M : sig class c : object method m : 'a. 'a -> 'a end end = struct class c = object method m : 'a. 'a -> 'a = fun x -> x end end let z = (new M.c)#m 1, (new M.c)#m "a"
end
module T9 = struct
module M : sig class a : object method b : b option end and b : object method a : a end end = struct class a = object method b : b option = None end and b = object method a = new a end end let z = (new M.b)#a#b
end
module T10 = struct
module M : sig class c : object ('s) method m : 's method n : int end end = struct class c = object (self) method m = self method n = 1 end end let z = (new M.c)#m#n
end
module T11 = struct
module M : sig class c : ?x:int -> unit -> object method m : int end end = struct class c ?(x = 1) () = object method m = x end end let z = (new M.c ())#m
end
module T12 = struct
module M : sig class c : object val x : int end end = struct class c = object val mutable x = 1 end end
end
module T13 = struct
module M : sig class c : object method private m : int end end = struct class c = object method private m = 1 end end class d = object inherit M.c method k = 2 end
end
module T14 = struct
module type S = sig class c : object method m : int end end module F (X : S) = struct let z = (new X.c)#m class d = object inherit X.c method k = 1 end end module A = F (struct class c = object method m = 3 end end) let z = A.z + (new A.d)#k + (new A.d)#m
end
module T15 = struct
module M : sig class type c = object method m : int end end = struct class c = object method m = 1 end end
end
module T16 = struct
module M : sig type c = < m : int > val v : c end = struct class c = object method m = 1 end let v = new c end
end
module T17 = struct
class type ['a] base = object ('self) method eq : 'self -> bool method v : 'a method copy : 'self end module M : sig class ['a] c : 'a -> ['a] base end = struct class ['a] c (x : 'a) = object (self : 'self) method eq (o : 'self) = o#v = x method v = x method copy = {< >} end end let z = let a = new M.c 1 in a#eq a#copy
end
module T18 = struct
module M : sig class c : object method m : < x : int; .. > -> int end end = struct class c = object method m : 'a. (< x : int; .. > as 'a) -> int = fun o -> o#x end end
end
module T19 = struct
module M : sig class virtual ['a] v : object method virtual get : 'a method twice : 'a * 'a end end = struct class virtual ['a] v = object (self) method virtual get : 'a method twice = self#get, self#get end end class i = object inherit [int] M.v method get = 3 end let z = (new i)#twice
end
module T20 = struct
module M : sig type t class c : t -> object method me : c method t : t end val mk : int -> t end = struct type t = int class c (x : t) = object method me = new c x method t = x end let mk x = x end let z = (new M.c (M.mk 1))#me#me#t
end
