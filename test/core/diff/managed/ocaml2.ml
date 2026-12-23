(* made by test/core/diff/managed/gen.py: seeds 25 to 191 *)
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
let p25 () =
let v1 : float ref = ref 1e21 in
let rec f2 (n3 : int) (p4 : int array) (p5 : int) : int = (tick ();
    (if (n3 <= 0) then ((fun x6 -> n3) n3) else (let v8 = (A (p5 land 1)) in
    (out 25 (show_l (List.map (fun x9 -> (List.length (List.rev [(-2); (-2147483646)]))) (List.map (fun x10 -> (p5 * 1)) (p5 :: [100; 1152921504606846975; (-4611686018427387904); 0]))));
    (p4.((imod (10 - n3) (Array.length p4))) <- (p4.((imod (-7) (Array.length p4))) + (p5 lsl 5));
    (f2 (n3 - 1) p4 (n3 * 7))))))) in
let rec f11 (n13 : int) (p14 : float) : float = (if (n13 <= 0) then p14 else (if ((Array.make 4 n13).(0) = (n13 / n13)) then (g12 (n13 - 1) ((5e-324 +. !v1) +. (2.5 /. p14))) else (g12 (n13 - 1) ((p14 /. 0.0) +. (p14 *. 2.5)))))
and g12 (n15 : int) (p16 : float) : float = (if (n15 <= 0) then p16 else (f11 (n15 - 1) (!v1 /. (float_of_int n15)))) in
let f17 (p18 : int) (p19 : float) (p20 : (int -> int)) : string = ((if (not ("" = "")) then (out 25 (show_i ((p18 + p18) * (p18 lor p18)));
    (v1 := ((sqrt !v1) *. (abs_float p19));
    (let rec loopi21 i21 = if i21 < 2 then (tick (); (out 25 (show_s (string_of_int 9007199254740990));
    loopi21 (i21 + 1))) in loopi21 0))));
    (let v22 = (cut_s ("" ^ "xyz")) in
    (let v24 = (cut_l (if (p19 <= neg_infinity) then (List.filter (fun x23 -> true) [(-2147483648); 1]) else ([4611686018427387903] @ [100]))) in
    (v1 := (float_of_int (f2 2 (Array.make 1 5) p18));
    "a")))) in
let rec f25 (l26 : int list) (p27 : int) : int = (tick ();
    (match l26 with [] -> (p27 - p27) | h28 :: t29 -> ((match (A 10) with A m30 -> p27 | B (m31, m32) -> (-7) | N (m33, m34) -> h28) + (f25 t29 (f2 2 (Array.make 5 (-1)) h28))))) in
  ((try (let module C = struct class virtual shape n = object (self) val mutable k = n method virtual area : int method k = k method grow a35 = k <- k + a35; self#area method twice = self#area * 2 initializer k <- k + 1 end class sq n = object inherit shape n as super method area = k * 3 method! grow a35 = super#grow (a35 * 2) + 1 end class ['a] st (x : 'a) = object val mutable l = [x] method push y = l <- y :: l method pop = match l with [] -> raise Not_found | y :: r -> l <- r; y method len = List.length l method copy = {< l = x :: l >} end end in let s = new C.sq ((((-2305843009213693953) land (-2)) - ((-7) - 100)) land 1023) in let t = object inherit C.sq 4 method! twice = 0 end in out 25 (show_l [s#grow 2; s#twice; s#k; t#grow 1; t#twice]); out 25 (show_l (List.map (fun o -> o#area) [(s :> C.shape); (t :> C.shape)])); let q = new C.st (("q\"uo\\te" ^ "a") ^ "Zz9") in q#push "z"; let c = q#copy in ignore (q#pop); out 25 (show_s (q#pop ^ c#pop)); out 25 (show_i c#len); (try ignore (q#pop) with Not_found -> out 25 "empty"); let r = object method m = 1 method n a35 = (a35 / ((-9007199254740992) + 3)) end in let f (o : < m : int; .. >) = o#m in out 25 (show_i (f r + r#n 2))) with x -> out 25 ("caught " ^ caught x));
    ((try (let module G = struct type _ e = Ci : int -> int e | Cb : bool -> bool e | Cif : bool e * 'a e * 'a e -> 'a e | Cadd : int e * int e -> int e | Clt : int e * int e -> bool e | Cp : 'a e * 'b e -> ('a * 'b) e | Cfst : ('a * 'b) e -> 'a e let rec ev : type a. a e -> a = function Ci n -> n | Cb b -> b | Cif (c, a, b) -> if ev c then ev a else ev b | Cadd (a, b) -> ev a + ev b | Clt (a, b) -> ev a < ev b | Cp (a, b) -> (ev a, ev b) | Cfst p -> fst (ev p) let rec size : type a. a e -> int = function Ci _ | Cb _ -> 1 | Cif (a, b, c) -> size a + size b + size c | Cadd (a, b) -> size a + size b | Clt (a, b) -> 1 + size a + size b | Cp (a, b) -> size a * size b | Cfst p -> size p end in let open G in let e = Cif (Clt (Ci (let rec go a37 = function [] -> a37 | x36 :: l -> go (x36 - (-1)) l in go 4611686018427387903 [100; 10]), Ci ((Array.length (Array.make 4 2)) - (Array.make 4 1).(0))), Cadd (Ci ((fun x38 -> (f25 [] x38)) (match (N ((A 7), (A 3))) with A m39 -> m39 | B (m40, m41) -> m40 | N (m42, m43) -> (-4611686018427387904))), Ci 1), Cfst (Cp (Cadd (Ci 2, Ci 3), Cb ((Array.length (Array.make 2 2)) < (9007199254740991 * 100))))) in out 25 (show_i (ev e)); out 25 (show_i (size e))) with x -> out 25 ("caught " ^ caught x));
    ((try (let g = Array.make 3 (fun x44 -> x44) in let r = Array.make 3 (ref 0) in for i45 = 0 to 2 do g.(i45) <- (fun x44 -> r.(i45) := !(r.(i45)) + x44 + i45; !(r.(0))) done; r.(1) <- ref 100; let u = g.(0) 1 in let v = g.(1) (if ((-4611686018427387903) = (-4611686018427387904)) then (List.fold_left (fun a48 x47 -> x47) 1152921504606846975 [2; 4611686018427387903; (-4611686018427387904)]) else ((-1) + 5)) in let w = g.(2) 5 in out 25 (show_l [u; v; w; !(r.(0)); !(r.(1)); !(r.(2))]); let s = Seq.(take 5 (unfold (fun n46 -> if n46 > 90 then None else Some (n46, n46 * 3 + 1)) 1)) in out 25 (show_l (List.of_seq (Seq.map (fun x44 -> x44 + 1) s)))) with x -> out 25 ("caught " ^ caught x));
    ((try (let c x y = out 25 (show_l [compare x y; Bool.to_int (x = y); Bool.to_int (x <= y)]) in let f49 = (abs_float (!v1 /. !v1)) in c [| f49; 1.0 |] [| (abs_float (float_of_int (-7))); nan |]; let p x y = out 25 (show_l [compare x y; Bool.to_int (x == y); compare (max x y) (min x y)]) in p (("q\"uo\\te" ^ "tab\tnl\n") ^ ("a" ^ "q\"uo\\te")) (("xyz" ^ "q\"uo\\te") ^ ("xyz" ^ "Zz9")); let q x y = out 25 (show_i (try compare x y with Invalid_argument _ -> 99)) in q (1, (fun x50 -> x50)) (2, (fun x50 -> x50)); q (1, (fun x50 -> x50 + ((2 + (-1)) - 100))) (1, (fun x50 -> x50)); let h x y = out 25 (show_b (Hashtbl.hash x = Hashtbl.hash y)) in h (1, "a", [2.0]) (1, "a", [2.0]); h 0.0 (-0.0); let i64 a b = out 25 (show_l [compare a b; Bool.to_int (a = b)]) in i64 (Int64.of_int (- (if (7 > 255) then (-1) else 255))) 3L; i64 (`A 1) (`B); i64 (Obj.magic 0) 1) with x -> out 25 ("caught " ^ caught x));
    ((try (let module R = struct type t = { mutable x : int; mutable l : int list; mutable f : float; k : int ref } end in let r = { R.x = (Array.length (Array.make 3 3)); l = ([2147483648; 7; (-2)] @ [100; 4611686018427387903; 1; (-4611686018427387902)]); f = (sqrt (-. !v1)); k = ref 0 } in let add = (fun a51 -> r.x <- r.x + a51; r.l <- a51 :: take r.l 5; r.f <- r.f *. 2.0; incr r.k; r.x) in let q = { r with x = 1 } in let u = add 3 in let v = add (List.fold_left (fun a53 x52 -> (Array.make 1 a53).(0)) (100 + (-2305843009213693953)) [9007199254740990]) in ignore (add v); q.x <- q.x + List.length r.l; out 25 (show_l (u :: v :: r.x :: q.x :: !(q.k) :: r.l)); out 25 (show_f r.f); out 25 (show_f q.f); out 25 (show_l q.l); out 25 (show_b (r == r && r <> q && r.k == q.k))) with x -> out 25 ("caught " ^ caught x));
    (try out 25 (show_f !v1) with x -> out 25 ("caught " ^ caught x)))))))
let () = program 25 p25

let p65 () =
let v1 : int = (-7) in
let v2 : int list = [(-2); 255; (-9007199254740991); (-2147483650)] in
let rec f3 (l4 : int list) (p5 : int) : int list = (tick ();
    (match l4 with [] -> [(-3); v1] | h6 :: t7 -> (cut_l ((if (v1 = p5) then (-2) else (p5 lxor p5)) :: (f3 t7 ((fun x8 -> v1) 9007199254740992)))))) in
  ((try (let ask n = perform (Ask n) in let inner f = (match f () with v -> v * 2 | effect (Ask n), k when n land 1 = 0 -> let r = continue k (ask (n / 2)) in out 65 ("in " ^ show_i r); r) in let outer f = (match f () with v -> v + 1 | effect (Ask n), k -> out 65 ("ask " ^ show_i n); (try continue k (n + 1) with E1 a9 -> ((fun x12 -> (Int.min (-2) a9)) (a9 + a9)))) in out 65 (show_i (outer (fun () -> inner (fun () -> let x10 = ask ((v1 + v1) mod (v1 * 4611686018427387903)) in let y11 = ask (Array.make 5 v1).(0) in if ((match (N ((A 100), (A (-7)))) with A m13 -> (-7) | B (m14, m15) -> m14 | N (m16, m17) -> x10) > (let rec go a19 = function [] -> a19 | x18 :: l -> go a19 l in go y11 v2)) then raise (E1 y11); x10 - y11))))) with x -> out 65 ("caught " ^ caught x));
    ((try (let q = Queue.create () in let l = ref [] in let spawn f = Queue.push f q in let rec next () = match Queue.take_opt q with Some f -> f () | None -> () in let run id f = (match f () with () -> l := (- id) :: !l; next () | exception E1 n20 -> l := n20 :: !l; next () | effect (Tell n20), k -> l := (id * 100 + (n20 land 63)) :: !l; spawn (fun () -> continue k ()); next ()) in spawn (fun () -> run 2 (fun () -> for i21 = 1 to 3 do perform (Tell i21) done)); spawn (fun () -> run 3 (fun () -> Fun.protect ~finally:(fun () -> l := 77 :: !l) (fun () -> perform (Tell 1); out 65 (show_i (ftoi (neg_infinity +. 5e-324))); perform (Tell 2)))); run 1 (fun () -> List.iter (fun x22 -> perform (Tell x22)) (match (N ((N ((A 2), (A (-1152921504606846974)))), (N ((A (-2305843009213693953)), (A (-7)))))) with A m23 -> (v1 :: v2) | B (m24, m25) -> v2 | N (m26, m27) -> [(-2305843009213693950); (-2147483649); 3])); out 65 (show_l (List.rev !l))) with x -> out 65 ("caught " ^ caught x));
    ((try (let cmp a b = out 65 (show_l [compare a b; compare b a; Bool.to_int (a = b); Bool.to_int (a < b); Bool.to_int (a >= b)]) in let v = (A 7) and w = (A 5) in cmp (cut_v v) (cut_v w); let a28 = (- v1) in let l = [(-4611686018427387903); 1152921504606846976; (-2305843009213693952)] in cmp (Some a28, l) (Some 3, (List.rev (3 :: v2))); cmp (Some ((1e-7 /. nan) +. (if (v1 <= 1) then 2.5 else nan))) (Some ((0.5 +. nan) +. (0.0 +. 2.5)))) with x -> out 65 ("caught " ^ caught x));
    ((try (let h = Hashtbl.create 1 in List.iter (fun x29 -> Hashtbl.replace h (x29 land 7) ((x29 / 7) / 7); Hashtbl.add h (-1) x29) ((Array.make 5 v1).(0) :: (if (2 > v1) then v2 else v2)); Hashtbl.remove h 3; Hashtbl.filter_map_inplace (fun k v -> if k = 2 then None else Some (v + k)) h; out 65 (show_l (List.sort compare (Hashtbl.fold (fun k v a -> k :: v :: a) h []))); out 65 (show_l (Hashtbl.find_all h (-1))); out 65 (show_i (Hashtbl.length h)); let b = Buffer.create 2 in Buffer.add_string b ""; Buffer.add_char b 'x'; Printf.bprintf b "%d|%5.2f|%S|%c|%b|%08x|%+d|%-6s|%i%%" (List.fold_left (fun a31 x30 -> (x30 + x30)) (ftoi 1e21) v2) ((3.0 +. 9007199254740993.0) -. (float_of_int v1)) (string_of_int (if (v1 <> v1) then v1 else v1)) 'q' (("tab\tnl\n" ^ "a") = ("q\"uo\\te" ^ "a")) ((let rec go a33 = function [] -> a33 | x32 :: l -> go (if (x32 = a33) then a33 else (-1)) l in go (Int.max v1 0) v2) land 65535) (Array.make 2 v1).(0) "ab" 3; out 65 (show_s (Buffer.contents b)); out 65 (Printf.sprintf "%g %h %e %.0f %*d" (0.0 /. (4611686018427387904.0 *. (-0.0))) (sqrt 5e-324) 1234.5 2.5 6 42); out 65 (show_s (Buffer.sub b 0 1))) with x -> out 65 ("caught " ^ caught x));
    ((try out 65 (show_i v1) with x -> out 65 ("caught " ^ caught x));
    (try out 65 (show_l v2) with x -> out 65 ("caught " ^ caught x)))))))
let () = program 65 p65

let v1_103 : float ref = ref 3.0
let rec f2_103 (n3 : int) (p4 : string) (p5 : (int -> int)) : string = (tick ();
    (if (n3 <= 0) then (string_of_int n3) else (let v6 = ref (f2_103 (n3 - 1) (cut_s (p4 ^ p4)) (fun x7 -> (n3 lsl 32))) in
    (out 103 (show_i ((3 - n3) * (if (n3 < (-2147483648)) then n3 else n3)));
    ((let rec loopi8 i8 = if i8 < 4 then (tick (); (v6 := (cut_s ((p4 ^ !v6) ^ (p4 ^ !v6)));
    ((match (let v9 = n3 in
    ()) with () -> () | exception E2 e10 -> (v6 := (cut_s (e10 ^ e10));
    out 103 (show_i (Array.make 1 i8).(0))));
    ((if ((not false) || (not (2 = n3))) then (let k11 x12 = (let v13 = x12 in
    (let v14 = !v1_103 in
    n3)) in
    (let v15 = (i8 > i8) in
    (out 103 (show_i (- ((-1) + n3)));
    (let v16 = i8 in
    ())))));
    (out 103 (show_i 0);
    loopi8 (i8 + 1)))))) in loopi8 0);
    ((let rec loopi17 i17 = if i17 < 4 then (tick (); (let v18 = [2; 2305843009213693952; 5] in
    ((let fin936535 () = v6 := (cut_s (!v6 ^ p4)) in match (out 103 (show_i ((let rec go a20 = function [] -> a20 | x19 :: l -> go x19 l in go i17 v18) lxor i17));
    v1_103 := (-. !v1_103)) with () -> fin936535 () | exception e -> fin936535 (); raise e);
    loopi17 (i17 + 1)))) in loopi17 0);
    (cut_s ((f2_103 (n3 - 1) (cut_s (p4 ^ !v6)) (fun x21 -> (100 - x21))) ^ ("a" ^ "0")))))))))
let rec f22_103 (n23 : int) : int list = (let exception Xret0_n23 of int list in try (tick ();
    (if (n23 <= 0) then (List.rev [7; (-7); 7]) else (let v24 = ref (f22_103 (n23 - 1)) in
    ((let fin843972 () = (if (n23 <> n23) then (raise (E1 n23))) in match ((if (not (n23 = (-2305843009213693952))) then (let v25 = (n23 > n23) in
    ()) else ());
    ((match (v24 := (List.map (fun x26 -> (-2)) !v24);
    (let v27 = [|(n23 lsr 0)|] in
    (let v28 = !v1_103 in
    (if ((-2) <= n23) then (raise (Xret0_n23 (List.rev [(-1); (-2); 3; (-1)]))))))) with () -> () | exception E2 e29 -> (let v30 = n23 in
    out 103 (show_i v30)));
    ((let rec loopi31 i31 = if i31 < 1 then (tick (); (out 103 (show_s ("Zz9" ^ "xyz"));
    loopi31 (i31 + 1))) in loopi31 0);
    (let v32 = ((-2) - n23) in
    ())))) with () -> fin843972 () | exception e -> fin843972 (); raise e);
    (cut_l ((List.filter (fun x33 -> (2 <> 0)) [0; (-1152921504606846976); (-1)]) @ (f22_103 (n23 - 2)))))))) with Xret0_n23 r -> r)
let p103 () = ((try (let module K = struct type t = int let compare a b = compare a b end in let module M = Map.Make (K) in let module S = Set.Make (K) in let m = List.fold_left (fun m x34 -> M.update x34 (function None -> Some 1 | Some y35 -> if y35 > 3 then None else Some (y35 + 1)) m) M.empty (([10; 3; 2] @ [10]) @ ([10; 1] @ [(-1)]) @ [5; 3; 8; 1]) in out 103 (show_l (List.concat_map (fun (a, b) -> [a; b]) (M.bindings m))); let s = S.of_list [5; 10; 255] and t = S.of_list (List.map (fun x36 -> (- 10)) (100 :: [255; 100; 3])) in out 103 (show_l (S.elements (S.union s t))); out 103 (show_l (S.elements (S.diff s t))); out 103 (show_l [S.cardinal (S.inter s t); compare s t; Bool.to_int (S.subset s t); M.cardinal m; M.fold (fun k _ a -> k - a) m 0]); out 103 (show_i (M.find ((0 / 10) / 3) m)); (match M.min_binding_opt m, M.max_binding_opt m with Some (a, _), Some (b, _) -> out 103 (show_l [a; b]) | _ -> ())) with x -> out 103 ("caught " ^ caught x));
    ((try (let module C = struct class virtual shape n = object (self) val mutable k = n method virtual area : int method k = k method grow a37 = k <- k + a37; self#area method twice = self#area * 2 initializer k <- k + 1 end class sq n = object inherit shape n as super method area = k * 3 method! grow a37 = super#grow (a37 * 2) + 1 end class ['a] st (x : 'a) = object val mutable l = [x] method push y = l <- y :: l method pop = match l with [] -> raise Not_found | y :: r -> l <- r; y method len = List.length l method copy = {< l = x :: l >} end end in let s = new C.sq ((Array.make 5 255).(0) land 1023) in let t = object inherit C.sq 4 method! twice = 0 end in out 103 (show_l [s#grow 2; s#twice; s#k; t#grow 1; t#twice]); out 103 (show_l (List.map (fun o -> o#area) [(s :> C.shape); (t :> C.shape)])); let q = new C.st (string_of_int 1) in q#push "z"; let c = q#copy in ignore (q#pop); out 103 (show_s (q#pop ^ c#pop)); out 103 (show_i c#len); (try ignore (q#pop) with Not_found -> out 103 "empty"); let r = object method m = 1 method n a37 = ((a37 lsl 32) mod (-3)) end in let f (o : < m : int; .. >) = o#m in out 103 (show_i (f r + r#n 2))) with x -> out 103 ("caught " ^ caught x));
    ((try (let a = Array.make_matrix 3 4 1 in let b = Array.init 3 (fun i38 -> Array.make (i38 + 1) i38) in a.(1).(2) <- 5; Array.blit a.(1) 1 a.(2) 0 3; Array.fill a.(0) 1 2 (-1); a.(1) <- b.(2); b.(2).(0) <- 9; out 103 (show_a (Array.concat (Array.to_list a))); out 103 (show_a (Array.append b.(1) (Array.sub a.(2) 1 2))); (try a.(10).(0) <- 1; out 103 "set" with Invalid_argument s -> out 103 s); Array.iteri (fun i38 r -> out 103 (show_i (Array.fold_right (fun x39 y40 -> x39 - y40) r i38))) a; let f = Array.of_list (List.map float_of_int (List.map (fun x41 -> (x41 mod (-3))) [2305843009213693952; 2])) in out 103 (show_i (Array.length f)); Array.stable_sort (fun x y -> compare y x) f; out 103 (String.concat "," (Array.to_list (Array.map show_f f)))) with x -> out 103 ("caught " ^ caught x));
    ((try (let module T = struct module type S = sig type t val z : t val f : t -> int -> t val s : t -> string end end in let run (module X : T.S) l = X.s (List.fold_left X.f X.z l) in let a = (module struct type t = int let z = (List.length [2305843009213693951; 9007199254740991; 7; 3]) let f a42 b43 = (if ((a42 = b43) || (a42 <= b43)) then (4611686018427387903 * a42) else ((-1) + a42)) let s = show_i end : T.S) in let b = (module struct type t = string let z = (("tab\tnl\n" ^ "Zz9") ^ (f2_103 1 "" (fun x44 -> x44))) let f a b = cut_s (a ^ show_i b) let s = show_s end : T.S) in let l = ((match (if ((-3) <> (-1)) then (A 1) else (A 10)) with A m45 -> m45 | B (m46, m47) -> m46 | N (m48, m49) -> 10) :: (if (1152921504606846978 > (-9007199254740992)) then [2147483649; 10; 4611686018427387903; 2147483649] else [(-1); 5; 9007199254740992])) in List.iter (fun m -> out 103 (run m l)) [a; b; a]; let mk (type u) (module X : T.S with type t = u) (x : u) = (module struct type t = u * int let z = (x, 0) let f (a, n) b = (X.f a b, n + 1) let s (a, n) = X.s a ^ "/" ^ show_i n end : T.S) in out 103 (run (mk (module struct type t = float let z = 0.5 let f a b = a +. float_of_int b let s = show_f end) (-. (!v1_103 +. !v1_103))) l)) with x -> out 103 ("caught " ^ caught x));
    ((try (let run s f = (match f () with v -> (fun s -> (v, s)) | exception E1 n50 -> (fun s -> (- n50, s + 1)) | effect (Ask n50), k -> (fun s -> continue k (Array.make 4 s).(0) (s + 1)) | effect (Tell n50), k -> (fun s -> if s > 1000 then discontinue k (E1 s) s else continue k () (s + (n50 land 15)))) s in let (r, s) = run 999 (fun () -> let x51 = perform (Ask (Array.make 5 5).(0)) in (try (out 103 (show_b (if ((-1152921504606846975) <> x51) then (x51 < 10) else (2147483647 > 5)));
    (out 103 (show_i x51);
    (let v53 = !v1_103 in
    v1_103 := (sqrt v53)))) with E2 e54 -> (out 103 (show_l (List.map (fun x55 -> x55) [2147483647; 5]));
    out 103 (show_i x51))); perform (Tell x51); let y52 = perform (Ask x51) in perform (Tell y52); (let rec go a57 = function [] -> a57 | x56 :: l -> go x56 l in go (y52 - x51) (2147483646 :: [10]))) in out 103 (show_i r); out 103 (show_i s)) with x -> out 103 ("caught " ^ caught x));
    ((try (let rec ones = 1 :: 2 :: ones in let rec even = function 0 -> true | n -> odd (n - 1) and odd = function 0 -> false | n -> even (n - 1) in let module N = struct type 'a t = Leaf | Two of 'a * ('a * 'a) t let rec size : 'a. 'a t -> int = function Leaf -> 0 | Two (_, t) -> 1 + 2 * size t end in out 103 (show_l (take ones 5)); out 103 (show_b (even ((-7) land 1023))); out 103 (show_i (N.size (N.Two (1, N.Two ((2, 3), N.Leaf))))); let rec f ?(d = 0) x58 = if d > 3 then x58 else f ~d:(d + 1) (imod (Int.max 1 (x58 - d)) 100003) in out 103 (show_i (f ((2 mod 5) land (2 * 10)))); let ( let* ) o f = match o with Some x -> f x | None -> None and ( +! ) a b = a * 10 + b in let r = (let* a59 = (if (((100 > (-7)) && (2305843009213693953 <> 1152921504606846978)) || (((-2305843009213693952) <= (-3)) || (100 < 2147483649))) then Some (((fun x61 -> (-2)) 9007199254740991) / (let rec go a63 = function [] -> a63 | x62 :: l -> go 0 l in go 7 [])) else None) in let* b60 = Some (((fun x64 -> 100) 1) / 7) in Some (a59 +! b60)) in out 103 (match r with None -> "none" | Some x -> show_i x)) with x -> out 103 ("caught " ^ caught x));
    (try out 103 (show_f !v1_103) with x -> out 103 ("caught " ^ caught x))))))))
let () = program 103 p103

let v1_183 : int ref = ref 255
let f2_183 (p3 : int) : int = (v1_183 := (Int.max ((fun x4 -> (Array.make 2 !v1_183).(0)) (!v1_183 - p3)) p3);
    (v1_183 := (((p3 lsl 5) land (p3 / 7)) + p3);
    2147483649))
let f5_183 () : string = (let exception Xret0_246 of string in try (let v8 = ref ((f2_183 !v1_183) < (!v1_183 + !v1_183)) in
    ((Fun.protect ~finally:(fun () -> (let k14 x15 = (let v16 = !v1_183 in
    (let v18 = (fun x17 -> 0) in
    ((!v1_183 + x15) / 7))) in
    ())) (fun () -> (v1_183 := (f2_183 4611686018427387902);
    (let v10 = (fun x9 -> (x9 - x9)) in
    (let v11 = (B (!v1_183, "xyz")) in
    (let rec loopi12 i12 = if i12 < 4 then (tick (); ((let v13 = !v1_183 in
    (out 183 (show_i ((v13 + 10) + (Array.make 2 i12).(0)));
    out 183 (show_i (Array.make 3 v13).(0))));
    loopi12 (i12 + 1))) in loopi12 0))))));
    (let v19 = 9007199254740993.0 in
    ((if (!v8 || (!v1_183 < (-3))) then ((try (out 183 (show_l ((-2305843009213693951) :: [(-1)]));
    (v8 := !v8;
    (out 183 (show_i (- (7 - !v1_183)));
    v8 := !v8))) with E1 e20 -> (v8 := (!v1_183 <> (-2147483646));
    out 183 (show_i !v1_183)));
    v1_183 := (- (!v1_183 - !v1_183))) else ((if ((v19 /. v19) = v19) then (let v21 = !v1_183 in
    ()) else (out 183 (show_i (match (N ((A (-9007199254740994)), (A !v1_183))) with A m22 -> (0 + m22) | B (m23, m24) -> ((fun x27 -> !v1_183) !v1_183) | N (m25, m26) -> !v1_183));
    ((if (not !v8) then (raise (Xret0_246 (string_of_int 3))) else ());
    (let v28 = "" in
    ()))));
    (if ((-3) = !v1_183) then (raise (Xret0_246 (if !v8 then "0" else ""))) else ())));
    (cut_s (if (!v1_183 = !v1_183) then (match (N ((A 1), (A 255))) with A m29 -> "xyz" | B (m30, m31) -> m31 | N (m32, m33) -> "q\"uo\\te") else ("xyz" ^ "tab\tnl\n"))))))) with Xret0_246 r -> r)
let p183 () = ((try (let g = Array.make 3 (fun x34 -> x34) in let r = Array.make 3 (ref 0) in for i35 = 0 to 2 do g.(i35) <- (fun x34 -> r.(i35) := !(r.(i35)) + x34 + i35; !(r.(0))) done; r.(1) <- ref 100; let u = g.(0) 1 in let v = g.(1) (if (0 > !v1_183) then (let rec go a38 = function [] -> a38 | x37 :: l -> go !v1_183 l in go !v1_183 [(-4611686018427387904); 10; (-3); (-7)]) else 7) in let w = g.(2) 5 in out 183 (show_l [u; v; w; !(r.(0)); !(r.(1)); !(r.(2))]); let s = Seq.(take 5 (unfold (fun n36 -> if n36 > 90 then None else Some (n36, n36 * 3 + 1)) 1)) in out 183 (show_l (List.of_seq (Seq.map (fun x34 -> x34 + 1) s)))) with x -> out 183 ("caught " ^ caught x));
    ((try (let f x39 = try (try if ((-3) <= 5) then raise (E2 (show_i x39)); 3 with E2 s when String.length s < 2 -> raise (E1 (String.length s)) | E1 a40 -> a40) with E1 a40 -> (Int.max (Array.make 4 1).(0) (f2_183 (-4611686018427387904))) in out 183 (show_l [f 1; f 12; f (((fun x41 -> !v1_183) !v1_183) - ((fun x42 -> 2305843009213693954) !v1_183))]); (try ignore (f 5); failwith "no" with Failure s | Invalid_argument s -> out 183 s); (try assert (!v1_183 > !v1_183) with Assert_failure (_, l, c) -> out 183 (show_b (l > 0 && c >= 0)))) with x -> out 183 ("caught " ^ caught x));
    ((try (let q = Queue.create () in let l = ref [] in let spawn f = Queue.push f q in let rec next () = match Queue.take_opt q with Some f -> f () | None -> () in let run id f = (match f () with () -> l := (- id) :: !l; next () | exception E1 n43 -> l := n43 :: !l; next () | effect (Tell n43), k -> l := (id * 100 + (n43 land 63)) :: !l; spawn (fun () -> continue k ()); next ()) in spawn (fun () -> run 2 (fun () -> for i44 = 1 to 3 do perform (Tell !v1_183) done)); spawn (fun () -> run 3 (fun () -> Fun.protect ~finally:(fun () -> l := 77 :: !l) (fun () -> perform (Tell 1); v1_183 := (if (2 <> !v1_183) then (10 + (-7)) else ((-7) + !v1_183)); perform (Tell 2)))); run 1 (fun () -> List.iter (fun x45 -> perform (Tell x45)) (List.map (fun x46 -> (3 + x46)) (List.filter (fun x47 -> (x47 > !v1_183)) [10; (-3); (-2)]))); out 183 (show_l (List.rev !l))) with x -> out 183 ("caught " ^ caught x));
    ((try (let module R = struct type p = { a : float; b : float } type n = { mutable v : p; mutable next : n option } end in let mk a b = { R.v = { R.a = a; b }; next = None } in let n1 = mk (float_of_int (5 lor !v1_183)) 1.0 in let n2 = mk 2.5 (1e-7 *. (nan /. 4611686018427387904.0)) in n1.next <- Some n2; let rec go n acc = match n with None -> acc | Some { R.v = { a; b }; next } -> go next (acc +. a -. b) in out 183 (show_f (go (Some n1) 0.0)); n2.v <- { n2.v with a = 9.0 }; (match n1 with { next = Some ({ v = { a; _ }; _ } as m); _ } -> m.next <- None; out 183 (show_f a) | _ -> ()); out 183 (show_f (go (Some n1) 0.5))) with x -> out 183 ("caught " ^ caught x));
    ((try (let q = Queue.create () in let l = ref [] in let spawn f = Queue.push f q in let rec next () = match Queue.take_opt q with Some f -> f () | None -> () in let run id f = (match f () with () -> l := (- id) :: !l; next () | exception E1 n48 -> l := n48 :: !l; next () | effect (Tell n48), k -> l := (id * 100 + (n48 land 63)) :: !l; spawn (fun () -> continue k ()); next ()) in spawn (fun () -> run 2 (fun () -> for i49 = 1 to 3 do perform (Tell !v1_183) done)); spawn (fun () -> run 3 (fun () -> Fun.protect ~finally:(fun () -> l := 77 :: !l) (fun () -> perform (Tell 1); (let rec loopi51 i51 = if i51 < 4 then (tick (); (v1_183 := (i51 * !v1_183);
    (v1_183 := ((fun x52 -> !v1_183) i51);
    loopi51 (i51 + 1)))) in loopi51 0); perform (Tell 2)))); run 1 (fun () -> List.iter (fun x50 -> perform (Tell x50)) (List.map (fun x53 -> ((-3) + !v1_183)) (List.map (fun x54 -> !v1_183) [255; 5]))); out 183 (show_l (List.rev !l))) with x -> out 183 ("caught " ^ caught x));
    ((try (let rec ones = 1 :: 2 :: ones in let rec even = function 0 -> true | n -> odd (n - 1) and odd = function 0 -> false | n -> even (n - 1) in let module N = struct type 'a t = Leaf | Two of 'a * ('a * 'a) t let rec size : 'a. 'a t -> int = function Leaf -> 0 | Two (_, t) -> 1 + 2 * size t end in out 183 (show_l (take ones 5)); out 183 (show_b (even ((f2_183 !v1_183) land 1023))); out 183 (show_i (N.size (N.Two (1, N.Two ((2, 3), N.Leaf))))); let rec f ?(d = 0) x55 = if d > 3 then x55 else f ~d:(d + 1) (imod ((Array.make 2 d).(0) - d) 100003) in out 183 (show_i (f 4611686018427387903)); let ( let* ) o f = match o with Some x -> f x | None -> None and ( +! ) a b = a * 10 + b in let r = (let* a56 = (if (255 > !v1_183) then Some (- (Array.make 5 3).(0)) else None) in let* b57 = Some (Array.make 2 a56).(0) in Some (a56 +! b57)) in out 183 (match r with None -> "none" | Some x -> show_i x)) with x -> out 183 ("caught " ^ caught x));
    (try out 183 (show_i !v1_183) with x -> out 183 ("caught " ^ caught x))))))))
let () = program 183 p183

let v1_191 : string ref = ref "tab\tnl\n"
let rec f2_191 (l3 : int list) (p4 : int) : int = (tick ();
    (match l3 with [] -> (p4 - p4) | h5 :: t6 -> ((max 10 4611686018427387903) + (f2_191 t6 (2147483648 - p4)))))
let p191 () = ((try (let exception X of int * string in let exception Y of { a : int; mutable b : int list } in let f n7 = Fun.protect ~finally:(fun () -> out 191 ("f" ^ show_i n7)) (fun () -> v1_191 := (cut_s ((string_of_int n7) ^ (!v1_191 ^ ""))); if ((!v1_191 ^ !v1_191) = (string_of_int n7)) then raise (X (n7, ((!v1_191 ^ "a") ^ (!v1_191 ^ "xyz")))) else if (255 > n7) then raise (Y { a = n7; b = [] }) else (List.length [3; 0; (-1)])) in List.iter (fun i8 -> match f i8 with v -> out 191 (show_i v) | exception X (a9, s) when a9 land 1 = 0 -> out 191 (s ^ show_i a9) | exception (X (a9, _) | Y { a = a9; _ }) -> out 191 (show_i (- a9)) | exception Y y -> y.b <- y.a :: y.b; out 191 (show_l y.b)) [2305843009213693953; 3; 4]) with x -> out 191 ("caught " ^ caught x));
    ((try out 191 (show_i (f2_191 [4611686018427387903; (-1)] 100)) with x -> out 191 ("caught " ^ caught x));
    ((try (let rec ones = 1 :: 2 :: ones in let rec even = function 0 -> true | n -> odd (n - 1) and odd = function 0 -> false | n -> even (n - 1) in let module N = struct type 'a t = Leaf | Two of 'a * ('a * 'a) t let rec size : 'a. 'a t -> int = function Leaf -> 0 | Two (_, t) -> 1 + 2 * size t end in out 191 (show_l (take ones 5)); out 191 (show_b (even (2305843009213693952 land 1023))); out 191 (show_i (N.size (N.Two (1, N.Two ((2, 3), N.Leaf))))); let rec f ?(d = 0) x10 = if d > 3 then x10 else f ~d:(d + 1) (imod d 100003) in out 191 (show_i (f (f2_191 [(-2147483648); (-2305843009213693951); (-7); 255] 0))); let ( let* ) o f = match o with Some x -> f x | None -> None and ( +! ) a b = a * 10 + b in let r = (let* a11 = (if (if ((-1152921504606846977) > 100) then (((-1) = 100) || (5 > 1152921504606846976)) else (255 > 2)) then Some 9007199254740990 else None) in let* b12 = Some a11 in Some (a11 +! b12)) in out 191 (match r with None -> "none" | Some x -> show_i x)) with x -> out 191 ("caught " ^ caught x));
    ((try (let open Effect.Shallow in let rec go : type b. int -> (b, int) continuation -> b -> int = fun st k v -> continue_with k v { retc = (fun r -> r + st); exnc = (function E1 n13 -> ((fun x16 -> ((fun x17 -> n13) (-7))) (f2_191 [] n13)) | e -> raise e); effc = (fun (type c) (e : c Effect.t) -> match e with Ask n13 -> Some (fun (k : (c, _) continuation) -> go (st + 1) k ((- n13) * (f2_191 [(-4611686018427387904); 7; (-3)] n13))) | Tell n13 -> Some (fun (k : (c, _) continuation) -> out 191 (show_i n13); go (st * 2 mod 1009) k ()) | _ -> None) } in out 191 (show_i (go 1 (fiber (fun x14 -> let y15 = perform (Ask x14) in perform (Tell y15); if ((f2_191 [5; (-4611686018427387902); (-1152921504606846976)] x14) <> (Array.make 5 x14).(0)) then raise (E1 y15); perform (Ask 3) - x14)) (let rec go a19 = function [] -> a19 | x18 :: l -> go (255 * 2) l in go (f2_191 [1152921504606846975; (-2); (-3)] 1152921504606846974) (List.map (fun x20 -> x20) [(-2); (-2); 7; (-2)]))))) with x -> out 191 ("caught " ^ caught x));
    (try out 191 (show_s !v1_191) with x -> out 191 ("caught " ^ caught x))))))
let () = program 191 p191
