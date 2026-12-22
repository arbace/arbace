(* CR11's OCaml slice 2, the speed program (doc/core/SPEC.md §23.7; bin/core-kernel ocaml-run-sample): compute loops of the
   program's own functions (calls and tail calls, closures, matches, exceptions, arrays, references, lists), timed on the
   core's evaluator over oi's machine and on oi's interpreter (CR11-16 (a)). *)

let rec fib n = if n < 2 then n else fib (n - 1) + fib (n - 2)

let rec loop acc i = if i = 0 then acc else loop (acc + (i land 7)) (i - 1)

type t = Leaf | Node of t * int * t

let rec insert x = function
  | Leaf -> Node (Leaf, x, Leaf)
  | Node (l, y, r) as n -> if x < y then Node (insert x l, y, r) else if x > y then Node (l, y, insert x r) else n

let rec sum = function Leaf -> 0 | Node (l, x, r) -> sum l + x + sum r

exception Found of int

let find a x = try Array.iteri (fun i y -> if y = x then raise (Found i)) a; -1 with Found i -> i

let sieve n =
  let a = Array.make (n + 1) true in
  let c = ref 0 in
  for i = 2 to n do
    if a.(i) then begin incr c; let j = ref (i * i) in while !j <= n do a.(!j) <- false; j := !j + i done end
  done;
  !c

let rec build n acc = if n = 0 then acc else build (n - 1) (n :: acc)
let rec mapf f = function [] -> [] | x :: r -> let y = f x in y :: mapf f r
let rec fold f acc = function [] -> acc | x :: r -> fold f (f acc x) r

let () =
  let t = ref Leaf in
  for i = 0 to 20000 do t := insert ((i * 7919) mod 20011) !t done;
  let a = Array.init 2000 (fun i -> i * 3) in
  let s = ref 0 in
  for i = 0 to 1999 do s := !s + find a (i * 3) done;
  let k = 3 in
  let l = mapf (fun x -> x * k + 1) (build 100000 []) in
  Printf.printf "%d %d %d %d %d %d\n" (fib 25) (loop 0 3000000) (sum !t) !s (sieve 300000) (fold ( + ) 0 l)
