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
external ( < ) : int -> int -> bool = "%ltint"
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
(* of the types of §36.28: a record by position, a u64, an f32 and a char OCaml's int and float, () the empty tuple *)
type ('a, 'b) result = Ok of 'a | Error of 'b
type color = Red | Green | Blue
type point = { x : int; y : int }
type mix = { n : int; f : float; c : int; o : string option; r : (int, string) result; e : color; p : point; l : int option list }
external hs_mix : mix -> mix = "hs_mix"
external hs_divmod : int -> int -> int * int = "hs_divmod"
external hs_f32 : float -> float = "hs_f32"
external hs_char : int -> int = "hs_char"
external hs_opt2 : int option option -> int option option = "hs_opt2"
external hs_unit : (unit option, unit) result -> (unit option, unit) result = "hs_unit"
external hs_counters : int -> (counter * int) list = "hs_counters"
external hs_counters_sum : counter list -> int = "hs_counters_sum"
type tag
external hs_tags : int -> tag list = "hs_tags"
external drop_tag : tag -> unit = "drop_tag"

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

(* the types of doc/core/SPEC.md §36.28, each through a function of Haskell's *)
let () = register "ml_mix" (fun (v : mix) -> let w = hs_mix v in { w with n = w.n + 1 })
let () = register "ml_div2" (fun a b -> let (q, r) = hs_divmod a b in (10 * q + r, "o"))
let () = register "ml_swap2" (fun ((g, k) : (int -> int * int) * int) -> (fun x -> let (a, b) = g x in (b, a + k)))
let () = register "ml_f32" (fun x -> hs_f32 x /. 3.)
let () = register "ml_char" (fun c -> hs_char c + 1)
let () = register "ml_opt2" (fun o -> hs_opt2 o)
(* a unit that is one: the constant 0 *)
let unit_of (u : unit) = match (magic u : int) with 0 -> () | _ -> exit 9
let () = register "ml_unit" (fun (r : (unit option, unit) result) ->
  (match r with Error u -> unit_of u | Ok (Some u) -> unit_of u | Ok None -> ()); hs_unit r)

(* a resource whose drops are counted: chips handed out and lent in a record, an option, a list, a result *)
type chip = { k : int }
type crate = { color : color; one : chip option; more : (chip * string) list; last : (chip, string) result }
type loan = { some : chip option; rest : chip list; final : (chip, string) result }
let freed = ref 0
let () = register "ml_chip_free" (fun (_ : chip) -> freed := !freed + 1)
let () = register "ml_chips_freed" (fun () -> !freed)
let () = register "ml_crate" (fun n ->
  if n = 0 then { color = Red; one = None; more = []; last = Error "empty" }
  else { color = Green; one = Some { k = 1 }; more = [({ k = 2 }, "a"); ({ k = 3 }, "b")]; last = Ok { k = 4 } })
let rec ks l = match l with [] -> 0 | c :: r -> c.k + ks r
let () = register "ml_loan" (fun l ->
  100 * (match l.some with None -> 0 | Some c -> c.k) + 10 * ks l.rest + (match l.final with Ok c -> c.k | Error _ -> 0))
(* a label of the third's that is a lone surrogate *)
let () = register "ml_labelled" (fun (_ : int) -> [({ k = 1 }, "a"); ({ k = 2 }, "b"); ({ k = 3 }, "\237\160\128")])
let () = register "ml_chips_after" (fun (g : int -> int) x -> let n = g x in [{ k = n }; { k = n + 1 }])

(* Haskell's counters lent and had in a list *)
let () = register "ml_counters_sum" (fun (l : (counter * int) list) -> sum (map (fun (c, k) -> hs_plus c k) l))
let () = register "ml_tags" (fun n ->
  try Ok (sum (map (fun t -> drop_tag t; 1) (hs_tags n))) with Foreign (_, m, _) -> Error m)
let () = register "ml_counters" (fun n ->
  try
    let cs = map (fun (c, _) -> c) (hs_counters (if n < 0 then 0 - n else n)) in
    let r =
      try
        (if n < 0 then match cs with _ :: c :: _ -> drop_counter c | _ -> ());
        Ok (hs_counters_sum cs)
      with Foreign (_, m, _) -> Error m in
    let rec drop l = match l with [] -> () | c :: r -> drop_counter c; drop r in
    drop (if n < 0 then match cs with c :: _ -> [c] | [] -> [] else cs); r
  with Foreign (_, m, _) -> Error m)
