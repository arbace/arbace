(* CR11's OCaml round trip, the sample (doc/core/SPEC.md §23; bin/core-kernel ocaml-sample): one program touching each Lambda
   node the lowering maps, its Lambda (ocaml-sample.ae) the native typer's (bin/oi's front end, simplified). *)

type shape = Dot | Circle of float | Rect of int * int | Named of string * shape

exception Bad of string

type counter = { mutable hits : int; label : string }

let area = function
  | Dot -> 0.
  | Circle r -> 3.14 *. r *. r
  | Rect (w, h) -> float_of_int (w * h)
  | Named (_, s) -> (match s with Dot -> -1. | _ -> 1.)

let add3 a b c = a + b + c
let add_10 = add3 4 6
let twice f x = f (f x)
let rec fact n = if n <= 1 then 1 else n * fact (n - 1)
let rec even n = n = 0 || odd (n - 1) and odd n = n <> 0 && even (n - 1)

let kind s = match s with "zero" -> 0 | "one" -> 1 | "two" -> 2 | _ -> -1

let safe_div a b = try a / b with Division_by_zero -> raise (Bad "div")

let classify n = match n with
  | 0 | 1 -> "small"
  | n when n < 0 -> "negative"
  | _ -> "large"

let sum_to n =
  let r = ref 0 in
  for i = 1 to n do r := !r + i done;
  let j = ref n in
  while !j > 0 do decr j done;
  !r + !j

let boxed a b = Int64.(add (mul a b) (shift_left 1L 3)), Int32.sub 7l 2l, Nativeint.logxor 5n 3n

let c = { hits = 0; label = "c" }
let bump () = c.hits <- c.hits + 1; c.hits

let lz = lazy (print_endline "forced"; fact 5)

let obj = object (self) val mutable n = 1 method get = n method inc = n <- n + 1; self#get end

let arr = [| 1; 2; 3 |]

let () =
  Printf.printf "%g %g %d %d %d %d %s\n" (area (Circle 1.)) (area (Named ("x", Dot))) (add_10 5) (twice (( * ) 2) 3) (fact 5)
    (kind "two") (if even 10 && odd 7 then "yes" else "no");
  (try ignore (safe_div 1 0) with Bad m -> print_endline m);
  print_endline (classify (-3) ^ classify 1 ^ classify 9);
  Printf.printf "%d %Ld %ld %nd %d\n" (sum_to 10) (let x, _, _ = boxed 3L 4L in x) (let _, y, _ = boxed 0L 0L in y)
    (let _, _, z = boxed 0L 0L in z) (bump () + bump ());
  Printf.printf "%d %d %d %s\n" (Lazy.force lz) (Lazy.force lz) (obj#inc) c.label;
  arr.(0) <- arr.(1) + Array.length arr;
  Printf.printf "%d %b %d\n" arr.(0) (3.5 > 2.0 && 1.0 <> 2.0) (Obj.tag (Obj.repr c))
