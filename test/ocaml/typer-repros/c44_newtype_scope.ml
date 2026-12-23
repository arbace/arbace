(* 2026-12-23: locally abstract types that stay in their scope (Typecore.type_newtype), one gone with its abbreviation's expansion *)
module T1 = struct
let f (type a) (x : a) = let r = ref [] in r := [x]; !r let z = f 1, f "a"
end
module T2 = struct
let f (type a) (x : a) = fun y -> [x; y] let z = f 1 2, f "a" "b"
end
module T3 = struct
type _ t = I : int t let f (type a) (t : a t) (x : a) : a = match t with I -> let r = ref 0 in r := x; !r + 1 let z = f I 2
end
module T4 = struct
let f (type a) (cmp : a -> a -> int) = let module S = Set.Make (struct type t = a let compare = cmp end) in fun l -> S.elements (S.of_list l) let z = f compare [3;1;2]
end
module T5 = struct
let f = fun (type a) -> fun (x : a) -> (x, (fun (type b) (y : b) -> (x, y)) 1) let z = f "a"
end
module T6 = struct
exception E of int let f (type a) (g : unit -> a) = let module M = struct exception X of a end in try raise (M.X (g ())) with M.X v -> v let z = f (fun () -> 1) + 1
end
module T7 = struct
let rec f : type a. a list -> a option = fun l -> match l with [] -> None | x :: _ -> ignore (f [1]); Some x
end
