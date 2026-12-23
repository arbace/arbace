(* two instances of a functor's class (Subst.rename_bound_idents) *)
module F (X : sig type t end) = struct class k = object method m (x : X.t) = x end end
module A = F (struct type t = int end) module B = F (struct type t = string end)
let f (a : A.k) = (a : B.k)
