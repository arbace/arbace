(* Queue 704's probes (tools/oneshot/oneshot.sh): OCaml 5's effects on oi (go/arbace/oi/thread.ae: a fiber a goroutine, perform and continue a hand-off).
   gen KIND N M DEPTH: switch (one generator, M round trips), mem (N generators suspended at their first yield),
   rr (N generators live, M rounds over them). "T wall_us cpu_ms count" for the timed part; "R ..." Gc.stat's live words
   (Go's HeapAlloc) and /proc/self/status's VmRSS after Gc.full_major at each measure. *)
open Effect
open Effect.Deep

external gettimeofday : unit -> float = "caml_unix_gettimeofday"

type _ Effect.t += Yield : int -> unit Effect.t

type r = Next of (unit, r) continuation | Done

let sink = ref 0

let rec deep d f = if d > 0 then (deep (d - 1) f; sink := !sink + 1) else f ()

let body () =
  let i = ref 0 in
  while true do perform (Yield !i); incr i done

let handler = {
  retc = (fun () -> Done);
  exnc = raise;
  effc = (fun (type a) (e : a Effect.t) ->
    match e with
    | Yield _ -> Some (fun (k : (a, r) continuation) -> Next k)
    | _ -> None) }

let start depth = match_with (fun () -> deep depth body) () handler

let next = function Next k -> continue k () | Done -> Done

let rss () =
  let ic = open_in "/proc/self/status" in
  let r = ref 0 in
  (try while true do
     let l = input_line ic in
     if String.length l > 6 && String.sub l 0 6 = "VmRSS:" then
       r := Scanf.sscanf (String.sub l 6 (String.length l - 6)) " %d" (fun x -> x)
   done with End_of_file -> ());
  close_in ic; !r * 1024

(* oi's Gc.full_major runs Go's collector only when a value has a finaliser (go/arbace/oi/ext_final.ae's finCollect): one, kept *)
let keep = ref 0
let () = Gc.finalise (fun _ -> ()) keep

let measure tag =
  Gc.full_major (); Gc.full_major ();
  let s = Gc.stat () in
  Printf.printf "R %s live_b=%d heap_b=%d rss=%d\n%!" tag (s.Gc.live_words * 8) (s.Gc.heap_words * 8) (rss ())

let () =
  let kind = Sys.argv.(1) and n = int_of_string Sys.argv.(2) and m = int_of_string Sys.argv.(3)
  and depth = int_of_string Sys.argv.(4) in
  let timed count f =
    let t0 = gettimeofday () and c0 = Sys.time () in
    f ();
    let t1 = gettimeofday () and c1 = Sys.time () in
    Printf.printf "T %.0f %.0f %d\n%!" ((t1 -. t0) *. 1e6) ((c1 -. c0) *. 1e3) count in
  (match kind with
  | "switch" ->
    let g = ref (start depth) in
    measure "before";
    timed m (fun () -> for _ = 1 to m do g := next !g done);
    measure "after";
    ignore (Sys.opaque_identity !g)
  | "enter" ->
    (* a handler installed and left: match_with around a computation that performs nothing *)
    let h = { retc = (fun x -> x); exnc = raise; effc = (fun (type a) (_ : a Effect.t) -> None) } in
    let acc = ref 0 in
    measure "before";
    timed m (fun () -> for i = 1 to m do acc := !acc + match_with (fun x -> x + 1) i h done);
    measure "after";
    ignore (Sys.opaque_identity !acc)
  | "mem" ->
    let a = Array.make n Done in
    measure "before";
    timed n (fun () -> for j = 0 to n - 1 do a.(j) <- start depth done);
    measure "after";
    ignore (Sys.opaque_identity a)
  | "rr" ->
    let a = Array.init n (fun _ -> start depth) in
    measure "before";
    timed (n * m) (fun () -> for _ = 1 to m do for j = 0 to n - 1 do a.(j) <- next a.(j) done done);
    measure "after";
    ignore (Sys.opaque_identity a)
  | _ -> failwith "kind");
  ignore (Sys.opaque_identity keep)
