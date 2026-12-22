(* CR8 between managed worlds (doc/core/SPEC.md §36.13): the OCaml side of the program trio. It is typed by the native typer
   against duo-stdlib/stdlib.mli (no unit of OCaml's library), its Lambda trio.ae, lowered by CR11 (arbace.kernel.ocaml) into
   trio.core. Each ml_ function is registered by its name, as Callback.register does: JavaScript's and Scheme's imports. scm_show
   and js_square are its imports. *)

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
external ( *. ) : float -> float -> float = "%mulfloat"
external ( mod ) : int -> int -> int = "%modint"

(* the imports *)
external scm_show : string -> unit = "scm_show"
external js_square : int -> int = "js_square"

(* another world's error in OCaml: its world, its text, the error itself (§36.5) *)
type foreign
exception Foreign of string * string * foreign
let () = register "arbace.foreign" (Foreign ("", "", magic 0))

(* values: text, numbers, bytes, lists *)
let rec join sep = function [] -> "" | [x] -> x | x :: r -> x ^ sep ^ join sep r
let () = register "ml_join" join
let () = register "ml_succ" (fun (n : int) -> n + 1)
let () = register "ml_big" (fun () -> 1 lsl 60)
let () = register "ml_half" (fun (n : int) -> float_of_int n /. 2.)
let () = register "ml_echo" (fun (s : string) -> s)
let () = register "ml_twice_bytes" (fun (b : string) -> b ^ b)
let rec sum = function [] -> 0 | x :: r -> x + sum r
let () = register "ml_sum" sum
let rec sum2 = function [] -> 0 | x :: r -> sum x + sum2 r
let () = register "ml_sum2" sum2

(* functions both ways *)
let rec map f = function [] -> [] | x :: r -> let y = f x in y :: map f r
let () = register "ml_map" (fun (f : int -> int) (l : int list) -> map f l)
let () = register "ml_adder" (fun n x -> n + x)
let () = register "ml_same" (fun (f : int -> int) -> f)
let () = register "ml_apply" (fun (f : int -> int) x -> f x)
let () = register "ml_wrap" (fun (f : int -> int) -> fun x -> f x)
let () = register "ml_call_js" (fun n -> js_square n + 1)

(* errors: OCaml's out, another world's caught *)
let () = register "ml_div" (fun (a : int) (b : int) -> a / b)
let () = register "ml_guard" (fun (f : int -> int) x ->
  try f x with Foreign (w, m, _) -> scm_show ("ocaml caught " ^ w ^ "'s: " ^ m); -1)

(* the interface types of cr8-types (doc/core/SPEC.md §36.19), each in OCaml's own form. Scalars: a u64 an int (63 bits, so
   2^62 and past the trap at the lower), an f32 a float, a char an int that is a Unicode scalar value (Uchar.t's) *)
let () = register "ml_u64_succ" (fun (n : int) -> n + 1)
let () = register "ml_f32_half" (fun (x : float) -> x /. 2.)
let () = register "ml_f32_third" (fun (x : float) -> x /. 3.)
(* a NaN of payload 1, Stdlib's nan (Go's math.NaN() too), or of payload 2, which no float32 holds (R3, CR8-T20) *)
external float_of_bits : int64 -> float = "caml_int64_float_of_bits"
(* and (F3, F5) a negative one of payload 1, and a signalling one of payload 1, which Go's float32 conversion quiets *)
let () = register "ml_nan" (fun (p : int) ->
  if p = 1 then float_of_bits 0x7FF8000000000001L else if p = 2 then float_of_bits 0x7FF8000000000002L
  else if p = -1 then float_of_bits 0xFFF8000000000001L else float_of_bits 0x7FF0000000000001L)
let () = register "ml_char_succ" (fun (c : int) -> c + 1)

(* option, result and enum: OCaml's own option and result (Stdlib's result, which duo-stdlib does not hold, written as it is
   there), and a variant of constant constructors *)
type ('a, 'b) result = Ok of 'a | Error of 'b
type color = Red | Green | Blue
let () = register "ml_opt_succ" (fun (o : int option) -> match o with None -> None | Some n -> Some (n + 1))
let () = register "ml_opt_opt" (fun (o : int option option) ->
  match o with None -> "none" | Some None -> "some none" | Some (Some _) -> "some some")
let () = register "ml_safe_div" (fun (a : int) (b : int) -> if b = 0 then Error "division by zero" else Ok (a / b))
let () = register "ml_res_flip" (fun (r : (int, string) result) -> match r with Ok n -> Error n | Error s -> Ok s)
let () = register "ml_color_next" (fun c -> match c with Red -> Green | Green -> Blue | Blue -> Red)

(* records: OCaml's own, by position (the interface's fields in the type's order); a record of floats a float array *)
type point = { x : int; label : string }
let () = register "ml_point_move" (fun (p : point) -> { x = p.x + 1; label = p.label ^ "'" })
type vec = { a : float; b : float }
let () = register "ml_vec_scale" (fun (v : vec) -> { a = v.a *. 2.; b = v.b *. 2. })
(* ill-typed OCaml (magic): a block of two boxed floats where a record of floats, a float array, is due; a pair where an option is *)
let () = register "ml_vec_bad" (fun (_ : int) -> (magic (1.5, 2.5) : vec))
let () = register "ml_opt_bad" (fun (n : int) -> (magic (n, n) : int option))
type person = { name : string; nick : string option }
let () = register "ml_greet" (fun (p : person) -> match p.nick with None -> p.name | Some n -> n)

(* several results: a tuple, a function's too *)
let () = register "ml_divmod" (fun (a : int) (b : int) -> (a / b, a mod b))
(* several results of two types (F2): OCaml's, and JavaScript's lowered into OCaml *)
let () = register "ml_num_str" (fun (n : int) -> (n + 1, "o"))
external js_num_str : int -> int * string = "js_num_str"
let () = register "ml_num_str_via_js" (fun (n : int) -> let (a, s) = js_num_str n in (a + 1, s ^ "!"))
let () = register "ml_apply2" (fun (f : int -> int * int) (x : int) -> let (a, b) = f x in a + b)

(* a handle inside another type: cell, a resource of OCaml's, handed out in a list, an option, a tuple and a record *)
type cell = { mutable v : int }
(* cell's drop, counted: what a drop_cell runs, never a handle the boundary made and freed unhanded (T10) *)
let freed = ref 0
let () = register "ml_cell_free" (fun (_ : cell) -> freed := !freed + 1)
let () = register "ml_cells_freed" (fun () -> !freed)
(* one cell twice in one result: two own handles of one object, whose drop would run twice (T19) *)
let () = register "ml_cells_twice" (fun (_ : int) -> let c = { v = 1 } in [c; c])
(* and not adjacent (F1): [c; d; c] *)
let () = register "ml_cells_cdc" (fun (_ : int) -> let c = { v = 1 } in let d = { v = 2 } in [c; d; c])
let rec cells k n = if k = n + 1 then [] else { v = k } :: cells (k + 1) n
let () = register "ml_cells" (fun (n : int) -> cells 1 n)
let rec cells_sum l = match l with [] -> 0 | c :: r -> c.v + cells_sum r
let () = register "ml_cells_sum" cells_sum
let () = register "ml_cell_opt" (fun (n : int) -> if n = 0 then None else Some { v = n })
let () = register "ml_cells_big" (fun (_ : int) -> [({ v = 1 }, 1); ({ v = 2 }, 2); ({ v = 3 }, 1152921504606846976)])
type named = { c : cell; label : string }
let () = register "ml_cell_named" (fun (n : int) -> { c = { v = n }; label = "named" })
(* a tally of Scheme's, lent: its handle given back as the third cell *)
type tally
let () = register "ml_cells_bad" (fun (t : tally) -> [{ v = 1 }; { v = 2 }; magic t])
