(* OCaml compiled through the core (doc/core/SPEC.md §32.12): what each mutant of the compiler breaks, with the constructs oi's
   programs hold less often. bin/core-kernel managed-compile ocaml sample judges the output against oi's. *)

exception Found of int

(* two functions in turn, 3 * 10^6 calls: no stack may grow *)
let rec ping n acc = if n = 0 then acc else pong (n - 1) (acc + 1)
and pong n acc = if n = 0 then acc else ping (n - 1) (acc + 1)

(* a self tail call whose turns' closures keep their own variables *)
let rec collect n fs = if n = 0 then fs else collect (n - 1) ((fun () -> n) :: fs)

(* a constant of each operation is a block of its own; one operation's is one block *)
let c1 () = [ 1; 2 ]
let c2 () = [ 1; 2 ]

(* a try in a guard, a try in a try *)
let pick f = function
  | Some n, _ when (try f n with Not_found -> false) -> "first"
  | _, Some n when (try f n with Not_found -> false) -> "second"
  | _ -> "none"

let nested x =
  match (try (match (try Some (10 / x) with Failure _ -> None) with Some 5 -> raise (Found 5) | v -> v) with Found n -> Some (-n)) with
  | Some n -> n
  | None -> 0

(* a static catch left from inside a try: match's exception case *)
let matched f x = match f x with n when n > 0 -> "positive" | n -> string_of_int n | exception Not_found -> "none"

module Make (O : sig type t val cmp : t -> t -> int end) = struct
  let rec insert x = function [] -> [ x ] | y :: r as l -> if O.cmp x y <= 0 then x :: l else y :: insert x r
  let sort l = List.fold_right insert l []
end
module I = Make (struct type t = int let cmp = compare end)

let inner x = if x > 0 then raise (Found x) else x
let middle x = 1 + inner x
let outer x = 2 * middle x

let () =
  Printf.printf "%d\n" (ping 3_000_000 0);
  List.iter (fun f -> Printf.printf "%d " (f ())) (collect 4 []);
  Printf.printf "\n%b %b\n" (c1 () == c1 ()) (c1 () == c2 ());
  let odd n = if n > 9 then raise Not_found else n land 1 = 1 in
  Printf.printf "%s %s %s\n" (pick odd (Some 3, None)) (pick odd (Some 12, Some 1)) (pick odd (Some 2, None));
  Printf.printf "%d %d %s\n" (nested 2) (nested 5) (try string_of_int (nested 0) with Division_by_zero -> "div");
  let look n = if n = 5 then raise Not_found else n in
  Printf.printf "%s %s %s\n" (matched look 1) (matched look (-1)) (matched look 5);
  List.iter (Printf.printf "%d ") (I.sort [ 3; 1; 2 ]);
  let partial = List.fold_left ( + ) in
  Printf.printf "\n%d\n" (partial 0 [ 1; 2; 3 ]);
  Printexc.record_backtrace true;
  (try ignore (outer 7) with Found n -> Printf.printf "found %d\n%s" n (Printexc.get_backtrace ()));
  (try ignore [| 1 |].(Sys.opaque_identity 1) with Invalid_argument m -> Printf.printf "%s\n%s" m (Printexc.get_backtrace ()))
