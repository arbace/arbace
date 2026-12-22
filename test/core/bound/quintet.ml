(* CR8 between managed worlds (doc/core/SPEC.md §36.25): the OCaml side of the program quintet. It is typed by the native typer
   against duo-stdlib/stdlib.mli (no unit of OCaml's library), its Lambda quintet.ae, lowered by CR11 (arbace.kernel.ocaml) into
   quintet.core. Each ml_ function is registered by its name, as Callback.register does. scm_show and the hs_ functions are its
   imports. *)

external register : string -> 'a -> unit = "caml_register_named_value"
external magic : 'a -> 'b = "%identity"
external length : string -> int = "%string_length"
external create : int -> bytes = "caml_create_bytes"
external blit : string -> int -> bytes -> int -> int -> unit = "caml_blit_string" [@@noalloc]
external to_string : bytes -> string = "%bytes_to_string"
let ( ^ ) a b =
  let r = create (length a + length b) in
  blit a 0 r 0 (length a); blit b 0 r (length a) (length b); to_string r
external ( lsl ) : int -> int -> int = "%lslint"
external float_of_int : int -> float = "%floatofint"
external ( /. ) : float -> float -> float = "%divfloat"
external ( +. ) : float -> float -> float = "%addfloat"
external not : bool -> bool = "%boolnot"
external exit : int -> 'a = "caml_sys_exit"

(* the imports *)
type counter
type turned = (int * bool * float) * (string * string) * int list * (int -> int)
external scm_show : string -> unit = "scm_show"
external hs_square : int -> int = "hs_square"
external hs_turn : turned -> turned = "hs_turn"
external hs_new : int -> counter = "hs_new"
external hs_plus : counter -> int -> int = "hs_plus"
external drop_counter : counter -> unit = "drop_counter"
external hs_lazy : int -> int list = "hs_lazy"

(* another world's error in OCaml: its world, its text, the error itself (§36.5) *)
type foreign
exception Foreign of string * string * foreign
let () = register "arbace.foreign" (Foreign ("", "", magic 0))

(* values *)
let calls = ref 0
let () = register "ml_succ" (fun (n : int) -> calls := !calls + 1; n + 1)
let () = register "ml_calls" (fun () -> !calls)
let () = register "ml_big" (fun () -> 1 lsl 60)
let () = register "ml_half" (fun (n : int) -> float_of_int n /. 2.)
let () = register "ml_echo" (fun (s : string) -> s)
let rec sum = function [] -> 0 | x :: r -> x + sum r
let () = register "ml_sum" sum

(* a value of every type that crosses, given to Haskell's hs_turn and turned again (as scm_via) *)
let () = register "ml_via" (fun (v : turned) ->
  let ((n, b, f), (s, y), l, g) = hs_turn v in
  (((n - 1, not b, f +. f), (s ^ "o", y ^ "\002"), (match l with [] -> [] | _ :: r -> r), (fun x -> g (g x))) : turned))

(* functions both ways *)
let rec map f = function [] -> [] | x :: r -> let y = f x in y :: map f r
let () = register "ml_map" (fun (f : int -> int) (l : int list) -> map f l)
let () = register "ml_adder" (fun n x -> n + x)
let () = register "ml_same" (fun (f : int -> int) -> f)
let () = register "ml_apply" (fun (f : int -> int) x -> f x)
let () = register "ml_call_hs" (fun n -> hs_square n + 1)

(* errors: OCaml's out, another world's caught; every one; OCaml's end of the program *)
let () = register "ml_div" (fun (a : int) (b : int) -> a / b)
let () = register "ml_guard" (fun (f : int -> int) x ->
  try f x with Foreign (w, m, _) -> scm_show ("ocaml caught " ^ w ^ "'s: " ^ m); -1)
let () = register "ml_any" (fun (f : int -> int) x -> try f x with _ -> -1)
let () = register "ml_exit" (fun (n : int) -> (exit n : int))
(* a result of Haskell's forced before it comes: its error the call's *)
let () = register "ml_lazy" (fun n -> try sum (hs_lazy n) with Foreign (w, m, _) -> scm_show ("ocaml caught " ^ w ^ "'s: " ^ m); -1)

(* a resource of OCaml's, handed to Haskell as an own handle, one that holds a closure; Haskell's counter used by OCaml *)
type box = { mutable n : int }
let () = register "ml_new" (fun n -> { n })
let () = register "ml_plus" (fun b k -> b.n <- b.n + k; b.n)
let () = register "ml_free" (fun b -> scm_show "box freed"; b.n <- -1)
let () = register "ml_count" (fun () ->
  let c = hs_new 20 in
  let _ = hs_plus c 2 in
  let r = hs_plus c 3 in
  drop_counter c; r)
let () = register "ml_lent" (fun c -> hs_plus c 5)
type holder = { f : int -> int }
let () = register "ml_hold" (fun f -> { f })
let () = register "ml_held" (fun h x -> h.f x)
