(* what looks like a weak variable's name and is none: quantified and unused, a newtype's, an underscore inside or last *)
let f : '_a. int -> int = fun x -> x
type r = { f : '_a. int }
type t = A : '_a. int -> t
let g (x : 'a_) (y : 'a1_b) = (x, y)
let h (type _a) (x : _a) = x
