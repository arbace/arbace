(* CR8 between managed worlds (doc/core/SPEC.md §36): the OCaml side of the program duo. It is typed by the native typer against
   duo-stdlib/stdlib.mli (no unit of OCaml's library), its Lambda duo.ae, lowered by CR11 (arbace.kernel.ocaml) into duo.core. Each
   scm_ external is an import from Scheme, each c_ external one from C; each ml_ function is registered by its name, as
   Callback.register does: Scheme's imports, C's exports. *)

external register : string -> 'a -> unit = "caml_register_named_value"
external magic : 'a -> 'b = "%identity"

(* a string's own primitives, with no library *)
external length : string -> int = "%string_length"
external create : int -> bytes = "caml_create_bytes"
external blit : string -> int -> bytes -> int -> int -> unit = "caml_blit_string" [@@noalloc]
external to_string : bytes -> string = "%bytes_to_string"
let ( ^ ) a b =
  let r = create (length a + length b) in
  blit a 0 r 0 (length a); blit b 0 r (length a) (length b); to_string r

(* the imports *)
type tally                                   (* a Scheme object, lent *)
type thunk = unit -> int
external scm_show : string -> unit = "scm_show"
external scm_even : int -> bool = "scm_even"
external scm_tally_add : tally -> int -> int = "scm_tally_add"
external c_fold : (int -> int) -> int -> int = "c_fold"

(* another world's error in OCaml: its world, its text, the error itself (§36.5) *)
type foreign
exception Foreign of string * string * foreign
let () = register "arbace.foreign" (Foreign ("", "", magic 0))

exception Broken of string

(* a list and strings; a list of tuples *)
let rec join sep = function [] -> "" | [x] -> x | x :: r -> x ^ sep ^ join sep r
let () = register "ml_join" join
let rec rev a = function [] -> a | x :: r -> rev (x :: a) r
let rec map f = function [] -> [] | x :: r -> let y = f x in y :: map f r
let () = register "ml_scale" (fun k l -> rev [] (map (fun (s, n) -> (s ^ "'", n * k)) l))
let () = register "ml_raw" (fun (n : int) -> if n = 0 then "a\xed\xa0\x80" else "a\xffb")
let () = register "ml_twice_bytes" (fun (b : string) -> b ^ b)
(* a cyclic list: no list at the lift, the trap and not a copy that never ends (§36.2; the review's F1) *)
let () = register "ml_cycle" (fun (n : int) -> let rec cyc = n :: 2 :: cyc in cyc)

(* closures both ways *)
let () = register "ml_map" (fun (f : int -> int) (l : int list) -> map f l)
let () = register "ml_adder" (fun n x -> n + x)
let () = register "ml_same" (fun (f : int -> int) -> f)
let () = register "ml_const" (fun (n : int) () -> n)
let () = register "ml_wrap" (fun (f : int -> int) -> fun x -> f x)
let kept = ref (fun (x : int) -> x)
let () = register "ml_keep" (fun f -> kept := f)
let () = register "ml_kept" (fun x -> !kept x)

(* errors: OCaml's own out, a foreign one caught, one passed on, a finally on its way *)
let () = register "ml_div" (fun (a : int) (b : int) -> a / b)
let () = register "ml_break" (fun (s : string) : int -> raise (Broken s))
(* a match with exception cases: the value's case after the try, reached by a static exit out of it (cr8-mc's review F3: the
   compiled try's exit mark) *)
let guard f =
  match f () with
  | v -> v
  | exception Foreign (w, m, _) -> scm_show ("ocaml caught " ^ w ^ "'s: " ^ m); -1
  | exception Broken s -> scm_show ("ocaml caught its own Broken " ^ s); -2
let () = register "ml_guard" (fun (f : int -> int) x -> guard (fun () -> f x))
let () = register "ml_finally" (fun (f : int -> int) x ->
  try let r = f x in scm_show "finally, after a value"; r with e -> scm_show "finally, after an error"; raise e)

(* tail position on each side of the boundary *)
let () = register "ml_odd" (fun n -> if n = 0 then false else scm_even (n - 1))

(* a resource of OCaml's, handed to Scheme as an own handle *)
type counter = { mutable n : int }
let () = register "ml_counter" (fun n -> { n })
let () = register "ml_count" (fun c k -> c.n <- c.n + k; c.n)
let () = register "ml_counter_free" (fun c -> scm_show "counter freed"; c.n <- -1)

(* a resource that holds a closure, for the cycle through an own handle (§36.4) *)
type holder = { f : int -> int }
let () = register "ml_hold" (fun f -> { f })
let () = register "ml_held" (fun h x -> h.f x)

(* a resource of Scheme's, lent for a call: used, kept, used after *)
let last : tally option ref = ref None
let () = register "ml_tally" (fun t -> last := Some t; scm_tally_add t 1 + scm_tally_add t 2)
let () = register "ml_tally_again" (fun () -> match !last with Some t -> guard (fun () -> scm_tally_add t 4) | None -> 0)

(* effects: a handler of OCaml's around a call into Scheme, whose callback performs *)
type _ eff += Ask : int eff
type ('a, 'b) stack
type last_fiber
type ('a, 'b) cont
external perform : 'a eff -> 'a = "%perform"
external runstack : ('a, 'b) stack -> ('c -> 'a) -> 'c -> 'b = "%runstack"
external resume : ('a, 'b) stack -> ('c -> 'a) -> 'c -> last_fiber -> 'b = "%resume"
external reperform : 'a eff -> ('a, 'b) cont -> last_fiber -> 'b = "%reperform"
external alloc_stack : ('a -> 'b) -> (exn -> 'b) -> ('c eff -> ('c, 'b) cont -> last_fiber -> 'b) -> ('a, 'b) stack = "caml_alloc_stack"
external take_cont : ('a, 'b) cont -> ('c, 'b) stack = "caml_continuation_use_noexc" [@@noalloc]
external last_of : ('a, 'b) cont -> last_fiber = "%field1"
exception Unhandled : 'a eff -> exn
let () = register "Effect.Unhandled" (Unhandled Ask)
let answering (n : int) (f : int -> int) x =
  let effc (type c) (e : c eff) (k : (c, int) cont) (l : last_fiber) : int =
    match e with
    | Ask -> resume (take_cont k) (fun (v : c) -> v) n (last_of k)
    | _ -> reperform e k l in
  runstack (alloc_stack (fun v -> v) (fun e -> raise e) effc) f x
let () = register "ml_ask" (fun x -> x + perform Ask)
let () = register "ml_answering" (fun n (f : int -> int) x -> answering n f x)
let () = register "ml_ask_handled" (fun x -> answering 30 (fun y -> y + perform Ask) x)
let () = register "ml_ask_through" (fun (f : int -> int) x ->
  try answering 30 f x with Foreign (w, m, _) -> scm_show ("ocaml caught " ^ w ^ "'s: " ^ m); -1 | Unhandled _ -> scm_show "unhandled"; -3)

(* the third world: C folds a closure of OCaml's, which may be Scheme's *)
let () = register "ml_fold" (fun (f : int -> int) n -> c_fold f n)
let () = register "ml_fold_guarded" (fun (f : int -> int) n -> guard (fun () -> c_fold f n))
let () = register "ml_apply1" (fun (f : int -> int) x -> f x)
