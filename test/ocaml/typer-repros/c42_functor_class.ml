(* 2026-12-23: a functor's class at an instance has the instance's types (Subst.rename_bound_idents and Ctype.nondep_class_declaration: env's fresh-class-types, typemod's nondep); each refused before *)
module T1 = struct
module F (X : sig type t val v : t end) = struct class ['a] k = object constraint 'a = < t : X.t; .. > method g (o : 'a) = o#t end end
module A = F (struct type t = int let v = 1 end)
let z = (new A.k)#g (object method t = 1 end)
end
module T2 = struct
module F (X : sig type t end) = struct class ['a] k = object constraint 'a = X.t list method g (o : 'a) = List.hd o end end
module A = F (struct type t = int end)
let z = (new A.k)#g [1]
end
module T3 = struct
module F (X : sig type t end) = struct class ['a] k = object method g (o : 'a) (t : X.t) = o end end
module A = F (struct type t = int end)
let z = (new A.k)#g [1] 2
end
module T4 = struct
module F (X : sig type t end) = struct type u = X.t list class ['a] k = object constraint 'a = u method g (o : 'a) = List.length o end end
module A = F (struct type t = int end)
let z = (new A.k)#g [1]
end
module T5 = struct
module F (X : sig type t val v : t end) = struct class ['a] k = object constraint 'a = < t : X.t; .. > method g (o : 'a) = o#t end let r = (new k)#g (object method t = X.v end) end
module A = F (struct type t = int let v = 1 end)
module B = F (struct type t = string let v = "a" end)
let u = A.r + 1 and s = B.r ^ "b"
let z = (new A.k)#g (object method t = 1 method q = 2 end)
end
module T6 = struct
module F (X : sig type t end) = struct class type ct = object method m : X.t -> X.t end  class c (x : X.t) = object method m (_ : X.t) = x end  let mk x : ct = new c x end
module I = struct type t = int end
module A = F (I)
let a : A.ct = new A.c 1  let b = (A.mk 2)#m 3 + a#m 4
class d = object inherit A.c 5 method n = 1 end
let e = (new d)#m 1 + (new d)#n
end
module T7 = struct
module F (X : sig type t end) = struct module N = struct class ['a] k = object method g (o : 'a) (t : X.t) = (o, t) end end end
module A = F (struct type t = int end) module B = F (struct type t = string end)
let z = (new A.N.k)#g [1] 2  let y = (new B.N.k)#g 1 "a"
end
module T8 = struct
module type S = sig type t class k : t -> object method m : t end end
module M : S with type t = int = struct type t = int class k x = object method m : int = x end end
let z = (new M.k 1)#m + 1
module N (Y : S with type t = string) = struct let v s = (new Y.k s)#m ^ "a" end
end
module T9 = struct
module F (X : sig type t end) = struct class k = object method m (x : X.t) = x end  type r = { o : k } end
module A = F (struct type t = int end) module B = F (struct type t = string end)
let f (a : A.k) (b : B.k) = (a#m 1, b#m "x")
let z = { A.o = new A.k } let y = { B.o = new B.k } let w = f z.A.o y.B.o
end
module T10 = struct
module F (X : sig type t end) = struct class virtual k = object method virtual m : X.t method n = 1 end end
include F (struct type t = int end)
class c = object inherit k method m = 3 end let z = (new c)#m + 1 let f (x : #k) = x#m + x#n let g = f (new c)
end
module T11 = struct
module F (X : sig type t end) () = struct type u = U of X.t class k = object method m (U x) = x end end
module A = F (struct type t = int end) ()
let z = (new A.k)#m (A.U 3) + 1
end
module T12 = struct
module F (X : sig type t end) = struct module G (Y : sig type t end) = struct class k = object method m (x : X.t) (y : Y.t) = (x, y) end end end
module A = F (struct type t = int end)  module B = A.G (struct type t = string end)
let z = (new B.k)#m 1 "a"
end
