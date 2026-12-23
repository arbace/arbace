(* 2026-12-23: a definition's named type variables, shared by its annotations and by no other definition (Typetexp's TyVarEnv): the right uses *)
module T1 = struct
let f (x : 'a) = let g (y : 'a) = (y, x) in g
end
module T2 = struct
let f (x : [> `A ] as 'a) = let g (y : 'a) = y in g `B
end
module T3 = struct
let f (x : 'a) (y : 'a) = [x; y]  let z = f 1 2, f "a" "b"
end
module T4 = struct
let rec f : 'a. 'a list -> int = function [] -> 0 | x :: r -> f [ [x] ] + f r
end
module T5 = struct
let f (type a) (x : a) (g : a -> 'b) = (g x : 'b) let z = f 1 string_of_int, f "a" String.length
end
module T6 = struct
let f x = let module M = struct let g (y : 'a) (z : 'a) = [y; z] let h (y : 'a) = y end in M.g x x, M.h 1, M.h "a"
end
module T7 = struct
class c = object method m = let f : 'a. 'a -> 'a = fun x -> x in (f 1, f "s") end let z = (new c)#m
end
module T8 = struct
type _ t = I : int t | S : string t let f : type a. a t -> a -> a = fun t x -> match t with I -> (x : a) + 1 | S -> x ^ "" let g (type a) (t : a t) (x : 'c) : 'c * a t = (x, t) let z = g I "a", g S 1
end
module T9 = struct
let o (x : 'a) = object method m : 'a = x method n (y : 'a) = [x; y] end let z = (o 1)#m + 1, (o "a")#n "b"
end
module T10 = struct
let f (x : 'a) = (x :> 'a) let g x = (x : [ `A ] :> [ `A | `B ]) let h (x : 'a) = ((x : 'a) :> 'a), 1 let z = h 1, h "a"
end
module T11 = struct
let f (x : 'a) = let g (type b) (y : b) (h : b -> 'a) = [h y; x] in g 1 (fun _ -> x), g "s" (fun _ -> x)
end
module T12 = struct
class ['a] c (x : 'a) = object (self : 's) method m : 'a = x method k (f : 'a -> 'b) : 'b list = [f x] constraint 'b = int end let z = (new c "a")#k String.length
end
module T13 = struct
let f (x : 'a option) = match x with Some (y : 'a) -> Some (y : 'a) | None -> (None : 'a option) let z = f (Some 1), f (Some "a")
end
