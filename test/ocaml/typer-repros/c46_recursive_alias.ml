(* 2026-12-23: a recursive alias in a declaration (Out_type.mark_loops): its signature printed with the alias, before without an end *)
module T1 = struct
type t = ([ `A of 'a list ] as 'a) list
end
module T2 = struct
let f (x : ('a list as 'b) * 'a * 'b) = x
end
module T3 = struct
type t = < m : 'a; n : int > as 'a let f (x : t) = x#m#m#n
end
module T4 = struct
type t = ([ `A of 'a | `B ] as 'a) let x : t = `A (`A `B)
end
module T5 = struct
type 'b t = ([ `N | `C of 'b * 'a ] as 'a) let rec len : int t -> int = function `N -> 0 | `C (_, r) -> 1 + len r let z = len (`C (1, `C (2, `N)))
end
