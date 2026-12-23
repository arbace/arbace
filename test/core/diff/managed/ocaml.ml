(* made by test/core/diff/managed/gen.py: seeds 59 to 442 *)
open Effect
open Effect.Deep
exception E1 of int
exception E2 of string
exception Fuel
type v = A of int | B of int * string | N of v * v
type _ Effect.t += Ask : int -> int Effect.t | Tell : int -> unit Effect.t
let fuel = ref 0
let lines = ref 0
let tick () = decr fuel; if !fuel < 0 then raise Fuel
let show_i = string_of_int
let show_f x = if x <> x then "nan" else Printf.sprintf "%.17g" x
let show_b = string_of_bool
let show_s s = "\"" ^ String.escaped s ^ "\""
let show_l l = "[" ^ String.concat "; " (List.map string_of_int l) ^ "]"
let show_a a = "|" ^ show_l (Array.to_list a)
let rec show_v = function A n -> "(A " ^ show_i n ^ ")" | B (n, s) -> "(B " ^ show_i n ^ " " ^ show_s s ^ ")" | N (l, r) -> "(N " ^ show_v l ^ " " ^ show_v r ^ ")"
let out id s = incr lines; if !lines < 120 then (print_int id; print_string (" " ^ s ^ "\n"))
let rec take l n = match l with x :: r when n > 0 -> x :: take r (n - 1) | _ -> []
let cut_l l = if List.length l > 9 then take l 9 else l
let cut_s s = if String.length s > 24 then String.sub s 0 24 else s
let cut_v v = let rec go n = function N (l, r) -> if n = 0 then A 0 else let r = go (n - 1) r in N (go (n - 1) l, r) | B (x, s) -> B (x, cut_s s) | v -> v in go 4 v
let ftoi x = if x > -1e18 && x < 1e18 then int_of_float x else 0
let imod a n = let r = a mod n in if r < 0 then r + n else r
let caught = function E1 n -> "E1 " ^ show_i n | E2 s -> "E2 " ^ show_s s | Fuel -> "Fuel" | Division_by_zero -> "div" | Invalid_argument s -> "invalid " ^ s
  | Not_found -> "not found" | Failure s -> "failure " ^ s | Fun.Finally_raised (E1 n) -> "finally E1 " ^ show_i n | Fun.Finally_raised _ -> "finally" | Match_failure _ -> "match"
  | Effect.Unhandled _ -> "unhandled" | Continuation_already_resumed -> "resumed" | CamlinternalLazy.Undefined -> "undefined" | _ -> "other"
let program id f = fuel := 3000; lines := 0;
  (match f () with () -> print_string (string_of_int id ^ " end\n") | exception x -> print_string (string_of_int id ^ " ended " ^ caught x ^ "\n"))
let p59 () =
let v1 : string ref = ref "Zz9" in
let f2 (p3 : int) : int = let p3 = ref p3 in (let exception Xret0_p3 of int in try ((if ((not (!p3 <> !p3)) || (if (0 <= 3) then (!p3 < !p3) else (!p3 = !p3))) then ((try (let v4 = 9007199254740992 in
    (let v5 = [] in
    out 59 (show_i (!p3 * 100)))) with E1 e6 -> (if (e6 = 1) then (raise_notrace (E1 e6))));
    ((match ((if (!p3 <> !p3) then (raise (Xret0_p3 !p3)) else ());
    v1 := (cut_s (!v1 ^ !v1))) with () -> () | exception E1 e7 -> (let k8 x9 = (let v10 = 10 in
    (if (!v1 = !v1) then (x9 lxor e7) else ((fun x11 -> (!p3 + !p3)) (if false then 1152921504606846978 else e7)))) in
    ()));
    ((let rec loopi12 i12 = if i12 < 2 then (tick (); (out 59 (show_v (N ((A (-7)), (A 4611686018427387903))));
    loopi12 (i12 + 1))) in loopi12 0);
    (let v13 = (2 mod 7) in
    ())))) else (let k14 x15 = (out 59 (show_l [9007199254740994; (-7); 3; 2]);
    ((!p3 + x15) lxor (if (x15 > x15) then x15 else x15))) in
    (p3 := ((!p3 + !p3) - (7 / (-1)));
    ((let rec loopi16 i16 = if i16 < 1 then (tick (); (let v17 = !p3 in
    (p3 := (k14 v17);
    loopi16 (i16 + 1)))) in loopi16 0);
    (if (!p3 <> !p3) then (raise (Xret0_p3 (ftoi 9007199254740993.0))))))));
    ((let rec loopi18 i18 = if i18 < 4 then (tick (); ((v1 := (string_of_int (ftoi 123456789012345680.0));
    ((let fin55185 () = out 59 (show_v (A 9007199254740991)) in match (p3 := (i18 + !p3);
    (v1 := (if true then !v1 else !v1);
    (let v19 = 0 in
    ()))) with () -> fin55185 () | exception e -> fin55185 (); raise e);
    (out 59 (show_i ((100 * !p3) + !p3));
    (let v20 = [1152921504606846975; 0] in
    ()))));
    loopi18 (i18 + 1))) in loopi18 0);
    ((let fin463086 () = ((try (let v22 = (A 0) in
    (out 59 (show_l [3]);
    p3 := (!p3 + !p3))) with (E1 _ | E2 _ | Division_by_zero | Invalid_argument _) -> (p3 := (match (A !p3) with A m24 -> !p3 | B (m25, m26) -> 2147483650 | N (m27, m28) -> !p3);
    (if ((2147483649 < !p3) || (2 <> !p3)) then (raise_notrace (E2 (if true then !v1 else !v1))))));
    (if (not true) then (raise_notrace (E2 (!v1 ^ !v1))))) in match ((let rec loopi21 i21 = if i21 < 5 then (tick (); (if (7 < (-1)) then (raise (Xret0_p3 (i21 + !p3))) else loopi21 (i21 + 1))) in loopi21 0);
    (if ("" = !v1) then (raise (Xret0_p3 (- !p3))))) with () -> fin463086 () | exception e -> fin463086 (); raise e);
    ((fun x29 -> (x29 + x29)) (List.length [3; 10; 2147483649; (-2)]))))) with Xret0_p3 r -> r) in
let rec f30 (n32 : int) (p33 : float) (p34 : int) (p35 : int) : int = (if (n32 <= 0) then p34 else (g31 (n32 - 1) ((p33 /. p33) -. ((-0.0) *. p33)) (Int.max (n32 + n32) (2305843009213693951 lor p35)) ((ftoi p33) lor (if (p35 <> (-7)) then n32 else 1152921504606846978))))
and g31 (n36 : int) (p37 : float) (p38 : int) (p39 : int) : int = (if (n36 <= 0) then p38 else (f30 (n36 - 1) ((0.5 -. p37) -. (p37 +. p37)) (- (n36 lor (-1))) ((Array.make 4 p39).(0) mod (Array.make 4 0).(0)))) in
let f40 (p41 : int) (p42 : int list) (p43 : int) : string = let p43 = ref p43 in ((Fun.protect ~finally:(fun () -> (let rec loopi47 i47 = if i47 < 3 then (tick (); (out 59 (show_b (!p43 <> 0));
    (if ((p41 = p41) || (i47 <> p41)) then (raise (E1 (1 / (-1)))) else loopi47 (i47 + 1)))) in loopi47 0)) (fun () -> (let v44 = ("tab\tnl\n" = !v1) in
    (try out 59 (show_i (f2 !p43)) with E2 e45 -> (let v46 = (A (-3)) in
    ())))));
    (p43 := (((ftoi 1e-7) + (!p43 / 2)) - ((!p43 + !p43) land (List.fold_left (fun a49 x48 -> a49) (-2147483646) p42)));
    ((let rec loopi50 i50 = if i50 < 2 then (tick (); (let v53 = (let rec go a52 = function [] -> a52 | x51 :: l -> go p41 l in go i50 p42) in
    loopi50 (i50 + 1))) in loopi50 0);
    ((let rec loopi54 i54 = if i54 < 5 then (tick (); ((let v56 = (fun x55 -> (if false then p41 else p41)) in
    ((if (i54 < p41) then (raise_notrace (E2 ("Zz9" ^ !v1))));
    out 59 (show_i (ftoi (0.1 /. nan)))));
    loopi54 (i54 + 1))) in loopi54 0);
    (cut_s (match (B ((!p43 + (-1)), !v1)) with A m57 -> ("a" ^ !v1) | B (m58, m59) -> (m59 ^ !v1) | N (m60, m61) -> !v1)))))) in
  ((try (let s = ref 0 in let r = (match (let x63 = perform (Ask (((fun x64 -> 3) 5) * (100 mod 10))) in (let v65 = (ftoi 1e21) in
    ()); perform (Tell x63); x63 + perform (Ask (x63 * (x63 * x63)))) with v -> v + !s | exception E1 n62 -> (((fun x66 -> n62) n62) asr 31) | effect (Ask n62), k -> if ((Int.min n62 n62) <> (n62 - n62)) then continue k 1 else (try continue k n62 with Not_found -> 7) | effect (Tell n62), k -> s := !s + n62; if ((f30 1 5e-324 n62 255) <= n62) then continue k () else discontinue k (E1 (f2 n62))) in out 59 (show_i r); out 59 (show_i !s)) with x -> out 59 ("caught " ^ caught x));
    ((try (let f a67 = out 59 (show_i ((a67 - a67) / (a67 + a67))); fun b68 c69 -> (ftoi ((-0.0) /. neg_infinity)) in let h = f (-2305843009213693953) in let k = h ((f30 60 4611686018427387904.0 (-9007199254740991) 0) - 7) in out 59 (show_i (k 1 + k 2)); let o ?(w = ((List.fold_left (fun a71 x70 -> 9007199254740991) 7 [(-1152921504606846975)]) + (min 100 1152921504606846976))) ~z a67 = (Array.make 3 a67).(0) in out 59 (show_i (o ~z:(- (1152921504606846974 lsl 62)) (((fun x72 -> x72) 9007199254740991) mod 3))); out 59 (show_i (o ~w:3 5 ~z:4)); let ap g x = g x in out 59 (show_i (ap f 1 2 3)); out 59 (show_i (ap h 2 3))) with x -> out 59 ("caught " ^ caught x));
    ((try (let r = (try (try Fun.protect ~finally:(fun () -> (let v74 = !v1 in
    ()); out 59 "fin") (fun () -> let x73 = perform (Ask (((-4611686018427387904) * (-1152921504606846978)) / 2)) in ((x73 + x73) - x73)) with Division_by_zero -> perform (Ask 1)) with effect (Ask n), k -> if n land 1 = 0 then continue k (n / 2) else discontinue k (E1 n)) in out 59 (show_i r)) with x -> out 59 ("caught " ^ caught x));
    ((try out 59 (show_i (f2 (255 lsl 32))) with x -> out 59 ("caught " ^ caught x));
    ((try (let module F (X : sig val n : int val f : int -> int end) = struct let n = ref X.n let f a75 = incr n; X.f (a75 + !n) end in let module A = F (struct let n = (Array.length (Array.make 2 255)) let f a75 = (f30 150 1e-7 a75 a75) end) in let module B = F (struct let n = 3 let f = A.f end) in out 59 (show_l [B.f 1; A.f 2; !B.n; !A.n])) with x -> out 59 ("caught " ^ caught x));
    ((try (let module G = struct type t = Done | Next of int * (unit, t) continuation end in let start f = match f () with () -> G.Done | effect (Tell n), k -> G.Next (n, k) in let rec pull acc = function G.Done -> acc | G.Next (n, k) -> out 59 (show_i n); pull (acc - n) (if n = 7 then (try discontinue k Not_found with Not_found -> G.Done) else continue k ()) in out 59 (show_i (pull ((String.length !v1) - ((-2) / (-3))) (start (fun () -> try List.iter (fun x76 -> (let v78 = (f40 0 [7; 0; 0] 100) in
    ()); perform (Tell ((f2 x76) lsr 0)); let y77 = x76 + 1 in if ((sqrt nan) <> (9007199254740993.0 +. 1e21)) then perform (Tell y77)) [2305843009213693950; 4611686018427387903; 0] with E1 x76 -> perform (Tell x76)))))) with x -> out 59 ("caught " ^ caught x));
    (try out 59 (show_s !v1) with x -> out 59 ("caught " ^ caught x))))))))
let () = program 59 p59

let v1_213 : int list ref = ref [7; 100]
let rec f2_213 (l3 : int list) (p4 : int) : int = (tick ();
    (match l3 with [] -> (let rec go a8 = function [] -> a8 | x7 :: l -> go x7 l in go p4 !v1_213) | h5 :: t6 -> (((fun x9 -> p4) 100) + (f2_213 t6 (h5 + p4)))))
let rec f10_213 (n12 : int) (p13 : int) (p14 : int) : int = (if (n12 <= 0) then p13 else (g11_213 (n12 - 1) (((fun x15 -> x15) n12) - (n12 land n12)) ((p14 lsl 62) / (p13 + p13))))
and g11_213 (n16 : int) (p17 : int) (p18 : int) : int = (if (n16 <= 0) then p17 else (f10_213 (n16 - 1) ((fun x19 -> ((fun x20 -> n16) x19)) 255) ((fun x21 -> (1152921504606846976 land x21)) ((fun x22 -> x22) p17))))
let rec f23_213 (n24 : int) (p25 : int) : string = (tick ();
    (if (n24 <= 0) then (cut_s ("0" ^ "q\"uo\\te")) else (if (not (1 = n24)) then (raise_notrace (E1 (p25 / 3))) else (cut_s ((if (p25 > p25) then "0" else "a") ^ (f23_213 (n24 - 1) (f10_213 3000 n24 p25)))))))
let p213 () = ((try out 213 (show_s (f23_213 2 (1152921504606846978 * (-2147483649)))) with x -> out 213 ("caught " ^ caught x));
    ((try out 213 (show_i (if ((-2) < 100) then (match (N ((A (-1)), (A 10))) with A m27 -> m27 | B (m28, m29) -> m28 | N (m30, m31) -> 10) else (f10_213 3000 0 2305843009213693953))) with x -> out 213 ("caught " ^ caught x));
    ((try (let fin808315 () = (let v33 = (nan <> 1e-7) in
    ()) in match (out 213 (show_s ("xyz" ^ (("" ^ "q\"uo\\te") ^ ("tab\tnl\n" ^ "xyz"))));
    (v1_213 := (cut_l (if (("tab\tnl\n" ^ "") = ("xyz" ^ "a")) then [(-7); 9007199254740992] else !v1_213));
    (let v32 = ((2147483647 mod 5) - (Int.min (-7) (-3))) in
    ()))) with () -> fin808315 () | exception e -> fin808315 (); raise e) with x -> out 213 ("caught " ^ caught x));
    ((try (try (if ((List.fold_left (fun a35 x34 -> 10) 0 !v1_213) = (ftoi 9007199254740993.0)) then (let v36 = (cut_s ("Zz9" ^ "tab\tnl\n")) in
    ())) with (E1 _ | E2 _ | Division_by_zero | Invalid_argument _) -> ((if ((not ((-7) > 100)) && ((-2147483648) <> 0)) then (let v38 = (cut_s ("a" ^ "xyz")) in
    ()) else ());
    (let v39 = ((-0.0) /. (infinity /. 9007199254740993.0)) in
    ()))) with x -> out 213 ("caught " ^ caught x));
    (try out 213 (show_l !v1_213) with x -> out 213 ("caught " ^ caught x))))))
let () = program 213 p213

let p307 () =
let v1 : float = (-1.5) in
let f2 (p3 : int) (p4 : string) (p5 : int) : string = (if ("Zz9" = p4) then (cut_s (p4 ^ "a")) else (cut_s ((if (p3 <> p3) then "xyz" else p4) ^ p4))) in
let f6 (p7 : int) : float = ((sqrt (v1 +. v1)) +. ((v1 /. v1) /. (-. (-0.0)))) in
  ((try (let f = function `Zero -> 0 | `One a8 -> (Int.max a8 (ftoi v1)) | `Two (a8, b9) -> ((b9 mod a8) asr 40) | `F x when x < 0.5 -> 1 | `F x -> ftoi x in out 307 (show_l (List.map f [`Zero; `One ((fun x10 -> x10) (2305843009213693952 + (-1152921504606846978))); `Two (((1 mod 10) - (2305843009213693952 lsl 32)), (((-1) + (-3)) - (7 + (-2)))); `F (if ("xyz" = "a") then (5e-324 -. v1) else (0.0 /. v1))]))) with x -> out 307 ("caught " ^ caught x));
    ((try (let f l o = match l, o with (a11 :: (b12 :: _ as t), Some 0) when (a11 = (b12 - b12)) -> ((Array.make 4 a11).(5) lxor (min 7 b12)) | (([a11] | [_; a11]), _) -> (a11 mod (Array.make 4 (-3)).(0)) | (a11 :: _, Some b12) -> (((fun x13 -> x13) b12) lor (a11 + a11)) | ([], None) -> 0 | ([] | _ :: _), _ -> 1 in out 307 (show_l [f [1; (-3); (-3); 0] None; f ((List.map (fun x14 -> x14) [7; 9007199254740990; 7; 4611686018427387903]) @ [255]) (Some 0); f (List.filter (fun x15 -> (x15 > x15)) [1; 0]) (Some 2305843009213693952)])) with x -> out 307 ("caught " ^ caught x));
    ((try (let a16 = (("a" ^ "Zz9") ^ "tab\tnl\n") in let b = Bytes.of_string (a16 ^ "ab") in Bytes.set b 0 'Z'; Bytes.unsafe_set b 1 (Char.chr ((-2) land 127)); out 307 (show_s (Bytes.to_string b)); out 307 (show_i (compare a16 "xyz")); (match String.index_opt a16 'a' with Some i -> out 307 (show_i i) | None -> ()); out 307 (show_s (String.sub a16 (List.length [2305843009213693952; 2147483649; 0]) 1))) with x -> out 307 ("caught " ^ caught x));
    (try out 307 (show_f v1) with x -> out 307 ("caught " ^ caught x)))))
let () = program 307 p307

let v1_315 : float = 4611686018427387904.0
let f2_315 (p3 : int) (p4 : int) : int = (let v7 = (let rec go a6 = function [] -> a6 | x5 :: l -> go (p4 + p4) l in go (p4 land p4) [255; 1]) in
    (out 315 (show_b ((- p3) <> (let rec go a9 = function [] -> a9 | x8 :: l -> go (Array.make 2 p4).(3) l in go (if (p4 <= v7) then p3 else p3) (List.map (fun x10 -> 2147483646) [100; 1; 2147483649; 1]))));
    p3))
let p315 () = ((try (let o = object (self) val mutable x = ((f2_315 (-2147483648) (-7)) / ((fun x12 -> x12) (-1))) method get = x method add a11 = x <- x + a11; self#hook a11 method hook a11 = if a11 > 0 then self#add (a11 / 2 - 1) else (let v13 = a11 in
    ()) end in o#add (1); out 315 (show_i o#get); (try o#add 100 with Stack_overflow -> ()); out 315 (show_i o#get)) with x -> out 315 ("caught " ^ caught x));
    (let v14 = 255 in
    ((try (let a15 = v14 and b16 = ((v14 + v14) lor (v14 - v14)) in out 315 (show_l [max_int + a15; min_int - b16; abs a15; a15 * b16; a15 lsr 1; lnot b16; compare a15 b16; succ a15; pred b16]); out 315 (Int64.to_string (Int64.mul (Int64.of_int a15) (Int64.add (Int64.of_int b16) 9007199254740993L))); out 315 (Int32.to_string (Int32.add (Int32.of_int a15) (Int32.shift_left (Int32.of_int b16) 7))); out 315 (Printf.sprintf "%d %x %5d|%-4d|%s" a15 b16 (Int64.to_int (Int64.shift_right (Int64.of_int b16) 3)) (Nativeint.to_int (Nativeint.neg (Nativeint.of_int a15))) (Int64.to_string (Int64.div Int64.min_int (Int64.of_int b16)))); out 315 (show_b (Int64.equal (Int64.of_int a15) (Int64.of_int b16) || Int32.compare (Int32.of_int a15) 5l > 0)); out 315 (show_i (Int64.to_int (Int64.of_float (float_of_int (a15 asr 12)))))) with x -> out 315 ("caught " ^ caught x));
    ((try out 315 (show_i v14) with x -> out 315 ("caught " ^ caught x));
    (try out 315 (show_f v1_315) with x -> out 315 ("caught " ^ caught x))))))
let () = program 315 p315

let v1_353 : float = (-0.0)
let rec f2_353 (l3 : int list) (p4 : int) : int = (tick ();
    (match l3 with [] -> p4 | h5 :: t6 -> ((f2_353 t6 (List.length [0; 255; (-3)])) - 9007199254740992)))
let p353 () = ((try (if ((-7) <= 1152921504606846976) then (let v7 = (- 1152921504606846978) in
    (if (if (v7 <= v7) then (v7 < v7) else false) then (raise (E2 ("0" ^ "0"))) else ()))) with x -> out 353 ("caught " ^ caught x));
    ((try (let n = ref 0 in let l = lazy (incr n; if !n < 2 && ((2305843009213693953 < 2305843009213693952) && (0 <> 2305843009213693951)) then raise Not_found; (((-3) mod (-3)) lsl 0)) in (try out 353 (show_i (Lazy.force l)) with Not_found -> out 353 "nf"); (try out 353 (show_i (Lazy.force l)) with Not_found -> out 353 "nf"); (match l with lazy x -> out 353 (show_i x) | exception Not_found -> ()); out 353 (show_i !n)) with x -> out 353 ("caught " ^ caught x));
    ((try (let a = [| v1_353; ((v1_353 *. 5e-324) *. (if (0 <= 9007199254740992) then v1_353 else 1e-7)); 1.5 |] in let b = Array.map (fun x -> x *. v1_353) a in for i8 = 0 to 3 do (try a.(i8) <- a.(i8) +. b.(2 - i8) with Invalid_argument _ -> out 353 (show_i i8)) done; Array.iter (fun x -> out 353 (show_f x)) a; out 353 (show_f (Array.fold_left ( +. ) 0.0 b)); out 353 (show_b (a = b)); out 353 (show_i (compare a b))) with x -> out 353 ("caught " ^ caught x));
    (try out 353 (show_f v1_353) with x -> out 353 ("caught " ^ caught x)))))
let () = program 353 p353

let v1_435 : string = "xyz"
let rec f2_435 (l3 : int list) (p4 : int) : int = (tick ();
    (match l3 with [] -> (ftoi 0.1) | h5 :: t6 -> ((String.length v1_435) + (f2_435 t6 (p4 + h5)))))
let p435 () = ((try (let module R = struct type t = { mutable x : int; y : float; f : int -> int } type fr = { mutable u : float; w : float } end in let r = { R.x = ((f2_435 [100] (-2305843009213693951)) mod 4611686018427387902); y = nan; f = (fun a7 -> ((a7 lxor a7) + (if false then a7 else a7))) } in let q = { r with R.x = r.f r.x } in r.x <- r.x + 1; q.x <- q.x - r.x; let z = { R.u = r.y; w = ((neg_infinity -. 1e308) *. ((-1.5) *. infinity)) } in z.u <- z.u +. z.w; let z2 = { z with w = z.u } in out 435 (show_l [r.x; q.x; q.f 2]); out 435 (show_f z.u); out 435 (show_b (z = z2 || compare z z2 < 0)); out 435 (show_f z2.w)) with x -> out 435 ("caught " ^ caught x));
    ((try (let n = ref 0 in let l = List.sort (fun a8 b9 -> incr n; if !n > 6 && (((fun x10 -> b9) b9) = (Array.make 1 b9).(0)) then raise (E1 !n); compare b9 a8) ([2; 3; 2305843009213693952; 2147483648] @ [4; -1; 9; 4611686018427387903]) in out 435 (show_l l); let t = Array.of_list l in Array.sort compare t; out 435 (show_a t); out 435 (show_l (List.concat_map (fun a8 -> [a8; ((a8 - a8) + (f2_435 [3] a8))]) l))) with x -> out 435 ("caught " ^ caught x));
    ((try (let module F (X : sig val n : int val f : int -> int end) = struct let n = ref X.n let f a11 = incr n; X.f (a11 + !n) end in let module A = F (struct let n = (f2_435 [255; (-1152921504606846978); 100] 1) let f a11 = (a11 * ((fun x12 -> a11) a11)) end) in let module B = F (struct let n = 3 let f = A.f end) in out 435 (show_l [B.f 1; A.f 2; !B.n; !A.n])) with x -> out 435 ("caught " ^ caught x));
    (try out 435 (show_s v1_435) with x -> out 435 ("caught " ^ caught x)))))
let () = program 435 p435

let p442 () =
let v1 : string ref = ref "xyz" in
let v2 : int ref = ref (-3) in
let rec f3 (n5 : int) (p6 : float) : float = (if (n5 <= 0) then p6 else (g4 (n5 - 1) (p6 -. (if (!v2 <= !v2) then p6 else 4611686018427387904.0))))
and g4 (n7 : int) (p8 : float) : float = (if (n7 <= 0) then p8 else (f3 (n7 - 1) (abs_float (p8 *. p8)))) in
  ((try (let n = ref 0 in let l = List.sort (fun a9 b10 -> incr n; if !n > 6 && (3 = b10) then raise (E1 !n); compare b10 a9) ([!v2; (-1152921504606846977); !v2] @ [4; -1; 9; 4611686018427387903]) in out 442 (show_l l); let t = Array.of_list l in Array.sort compare t; out 442 (show_a t); out 442 (show_l (List.concat_map (fun a9 -> [a9; (if (a9 <= (-3)) then (1152921504606846974 + !v2) else ((-1) * a9))]) l))) with x -> out 442 ("caught " ^ caught x));
    ((try out 442 (show_i ((min !v2 !v2) + (min !v2 10))) with x -> out 442 ("caught " ^ caught x));
    ((try (if ((4611686018427387902 - !v2) > (!v2 / !v2)) then (let k11 x12 = (let exception Xret0_x12 of int in try ((let rec loopi13 i13 = if i13 < 5 then (tick (); (out 442 (show_i ((!v2 / 7) - (if (i13 <> x12) then (-2305843009213693954) else 100)));
    (if ((i13 < !v2) || (2305843009213693954 > !v2)) then (raise (Xret0_x12 (List.length []))) else loopi13 (i13 + 1)))) in loopi13 0);
    (Int.min (2147483649 / !v2) (ftoi 1e308))) with Xret0_x12 r -> r) in
    ((let rec loopi14 i14 = if i14 < 5 then (tick (); (((let rec loopi15 i15 = if i15 < 3 then (tick (); (v1 := (match (if ((-1152921504606846977) <> !v2) then (A 1152921504606846978) else (A 255)) with A m16 -> !v1 | B (m17, m18) -> m18 | N (m19, m20) -> !v1);
    (v2 := (i15 + i15);
    loopi15 (i15 + 1)))) in loopi15 0);
    (out 442 (show_v (A (i14 - !v2)));
    out 442 (show_b ((((-2) = i14) && (i14 > !v2)) && (5e-324 <> (-1.5))))));
    loopi14 (i14 + 1))) in loopi14 0);
    v1 := (cut_s ((string_of_int !v2) ^ !v1)))) else ()) with x -> out 442 ("caught " ^ caught x));
    ((try (let r = ref (Array.make 3 !v2).(0) and n = ref 0 in while !n < 4 do let i21 = !n and a22 = !r in (let rec loopi23 i23 = if i23 < 2 then (tick (); (let v24 = (A 2) in
    (if (!v2 <= a22) then loopi23 (i23 + 1) else (out 442 (show_i (i23 lor (List.fold_left (fun a26 x25 -> (-3)) i21 [0; 5; 2; (-3)])));
    (let v27 = v24 in
    loopi23 (i23 + 1)))))) in loopi23 0); r := !r + (if (neg_infinity = 2.5) then (100 land i21) else !v2); incr n done; for i21 = 3 downto 1 do let a22 = !r in r := !r - ((a22 mod i21) - (7 lsl 40)) done; out 442 (show_i !r)) with x -> out 442 ("caught " ^ caught x));
    ((try out 442 (show_s !v1) with x -> out 442 ("caught " ^ caught x));
    (try out 442 (show_i !v2) with x -> out 442 ("caught " ^ caught x)))))))
let () = program 442 p442
