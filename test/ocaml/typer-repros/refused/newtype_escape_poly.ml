(* the same through an explicitly polymorphic annotation *)
let l = ref [] let f : type a. a -> unit = fun x -> l := x :: !l
