(* made by test/core/diff/managed/gen.py: seeds 1 to 213 *)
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
let v1_1 : int list ref = ref [(-1)]
let v2_1 : int list ref = ref !v1_1
let v3_1 : int list ref = ref !v2_1
let f4_1 (p5 : int) : int = (let v10 = ((let rec go a7 = function [] -> a7 | x6 :: l -> go x6 l in go p5 !v1_1) + (let rec go a9 = function [] -> a9 | x8 :: l -> go (-2147483648) l in go p5 !v2_1)) in
    ((Array.make 1 p5).(0) land p5))
let p1 () = ((try (let a11 = (("q\"uo\\te" ^ "0") ^ (string_of_int (-2147483650))) in let b = Bytes.of_string (a11 ^ "ab") in Bytes.set b 0 'Z'; Bytes.unsafe_set b 1 (Char.chr ((((-1) * (-2)) lxor (f4_1 7)) land 127)); out 1 (show_s (Bytes.to_string b)); out 1 (show_i (compare a11 ((match (A 2147483649) with A m12 -> "Zz9" | B (m13, m14) -> "a" | N (m15, m16) -> "tab\tnl\n") ^ ("a" ^ "a")))); (match String.index_opt a11 'a' with Some i -> out 1 (show_i i) | None -> ()); out 1 (show_s (String.sub a11 (f4_1 255) 1))) with x -> out 1 ("caught " ^ caught x));
    ((try (if ((not (255 <> 2147483648)) || (7 > 3)) then (let v17 = (cut_v (B ((f4_1 4611686018427387903), ("tab\tnl\n" ^ "xyz")))) in
    (out 1 (show_i ((fun x18 -> (x18 lsl 13)) ((-1) * 10)));
    ((match (v1_1 := !v1_1;
    (out 1 (show_i (max (max 1152921504606846974 100) 3));
    (if (((-7) mod (-3)) < ((-7) + 3)) then ((if (4611686018427387902 <= 5) then (raise (E1 2)));
    v2_1 := (cut_l (1 :: !v2_1))) else (out 1 (show_i (((-2) mod 0) - (match (B ((-7), "q\"uo\\te")) with A m19 -> 100 | B (m20, m21) -> m20 | N (m22, m23) -> 4611686018427387903)));
    (let v24 = (-3) in
    ()))))) with () -> () | exception (E1 _ | E2 _ | Division_by_zero | Invalid_argument _) -> ((if (if (2 <> (-9007199254740990)) then ((-4611686018427387904) < 7) else (not ((-7) < (-2)))) then (v1_1 := (List.map (fun x26 -> x26) [2; 2305843009213693953]);
    ((if ("xyz" = "") then (raise_notrace (E1 (2305843009213693950 + 255))));
    (if (7 < 7) then (raise (E1 (match (B (2147483646, "xyz")) with A m27 -> m27 | B (m28, m29) -> m28 | N (m30, m31) -> (-4611686018427387902))))))) else (let k32 x33 = (v3_1 := [2305843009213693954];
    (if ((x33 > x33) && (x33 = 1152921504606846978)) then (raise (E2 "xyz")) else x33)) in
    (let v34 = (-7) in
    v3_1 := !v2_1)));
    (let fin142339 () = out 1 (show_v v17) in match (let v35 = !v2_1 in
    (out 1 (show_i (255 * (-2)));
    ((if ("0" = "q\"uo\\te") then (raise (E2 "a")) else ());
    (let v37 = (fun x36 -> x36) in
    ())))) with () -> fin142339 () | exception e -> fin142339 (); raise e)));
    (let rec loopi38 i38 = if i38 < 1 then (tick (); ((let k39 x40 = (v3_1 := (List.rev [1152921504606846978]);
    (x40 / 7)) in
    out 1 (show_i (i38 lor (f4_1 i38))));
    loopi38 (i38 + 1))) in loopi38 0)))) else ()) with x -> out 1 ("caught " ^ caught x));
    ((try (let f a41 = (let v45 = (fun x44 -> ((-3) + a41)) in
    ()); fun b42 c43 -> (let rec go a47 = function [] -> a47 | x46 :: l -> go a47 l in go (- a41) (!v1_1 @ !v2_1)) in let h = f (Array.make 1 5).(0) in let k = h (-2147483647) in out 1 (show_i (k 1 + k 2)); let o ?(w = (if ((9007199254740990 <> 2147483649) || (2305843009213693953 = (-1))) then (f4_1 (-1152921504606846974)) else (2 - 9007199254740990))) ~z a41 = ((a41 + 100) - (w / 7)) in out 1 (show_i (o ~z:(f4_1 10) ((fun x48 -> (f4_1 x48)) (Array.length (Array.make 1 2))))); out 1 (show_i (o ~w:3 5 ~z:4)); let ap g x = g x in out 1 (show_i (ap f 1 2 3)); out 1 (show_i (ap h 2 3))) with x -> out 1 ("caught " ^ caught x));
    ((try out 1 (show_i (f4_1 (2 / (-1)))) with x -> out 1 ("caught " ^ caught x));
    ((try v2_1 := (cut_l (List.map (fun x49 -> ((fun x50 -> ((fun x51 -> (-2)) x50)) (f4_1 x49))) ((match (A 4611686018427387903) with A m52 -> m52 | B (m53, m54) -> m53 | N (m55, m56) -> (-2)) :: (List.rev [3; 1; 5; 1])))) with x -> out 1 ("caught " ^ caught x));
    ((try out 1 (show_l !v1_1) with x -> out 1 ("caught " ^ caught x));
    ((try out 1 (show_l !v2_1) with x -> out 1 ("caught " ^ caught x));
    (try out 1 (show_l !v3_1) with x -> out 1 ("caught " ^ caught x)))))))))
let () = program 1 p1

let v1_2 : string ref = ref "0"
let v2_2 : int ref = ref 255
let rec f3_2 (n4 : int) (p5 : int list) : string = (tick ();
    (if (n4 <= 0) then (cut_s ("tab\tnl\n" ^ !v1_2)) else (out 2 (show_i (match (B ((!v2_2 lsl 2), (if ((-2) <> n4) then "q\"uo\\te" else !v1_2))) with A m7 -> (!v2_2 * n4) | B (m8, m9) -> (Int.max n4 m8) | N (m10, m11) -> !v2_2));
    (let k12 x13 = ((if (n4 <= (n4 * x13)) then (let v15 = (fun x14 -> (-2)) in
    ()) else v1_2 := (if (!v2_2 <= n4) then !v1_2 else !v1_2));
    ((fun x16 -> (n4 mod x16)) (!v2_2 - x13))) in
    ((Fun.protect ~finally:(fun () -> (let rec loopi22 i22 = if i22 < 2 then (tick (); ((if (1e-7 <> (-0.0)) then (raise (E1 (i22 * i22))));
    loopi22 (i22 + 1))) in loopi22 0)) (fun () -> v2_2 := ((match (A n4) with A m17 -> !v2_2 | B (m18, m19) -> m18 | N (m20, m21) -> n4) - !v2_2)));
    (v1_2 := (cut_s ((string_of_int (n4 land !v2_2)) ^ ((!v1_2 ^ !v1_2) ^ (string_of_int !v2_2))));
    (cut_s ((f3_2 (n4 - 2) p5) ^ ("0" ^ !v1_2)))))))))
let p2 () = ((try out 2 (show_i ((fun x23 -> x23) (match (A (let rec go a30 = function [] -> a30 | x29 :: l -> go a30 l in go 9007199254740992 [(-1); 1152921504606846978; (-7)])) with A m24 -> (m24 + (-2147483649)) | B (m25, m26) -> (-4611686018427387904) | N (m27, m28) -> !v2_2))) with x -> out 2 ("caught " ^ caught x));
    ((try (let o = object (self) val mutable x = (Array.make 5 (-2305843009213693954)).(0) method get = x method add a31 = x <- x + a31; self#hook a31 method hook a31 = if a31 > 0 then self#add (a31 / 2 - 1) else (Fun.protect ~finally:(fun () -> (out 2 (show_v (B (7, !v1_2)));
    (if (4611686018427387902 < a31) then (raise (E1 (!v2_2 + 10)))))) (fun () -> (out 2 (show_i ((let rec go a33 = function [] -> a33 | x32 :: l -> go (-1) l in go 9007199254740990 [1; (-3); (-1); 255]) + ((fun x34 -> a31) !v2_2)));
    (v2_2 := a31;
    (let v35 = (A (-2)) in
    v1_2 := (cut_s ("tab\tnl\n" ^ !v1_2))))))) end in o#add (1); out 2 (show_i o#get); (try o#add (if (!v2_2 <= !v2_2) then !v2_2 else !v2_2) with Stack_overflow -> ()); out 2 (show_i o#get)) with x -> out 2 ("caught " ^ caught x));
    ((try (let n = ref 0 in let l = lazy (incr n; if !n < 2 && (if (!v1_2 = "a") then (!v2_2 < !v2_2) else false) then raise Not_found; !v2_2) in (try out 2 (show_i (Lazy.force l)) with Not_found -> out 2 "nf"); (try out 2 (show_i (Lazy.force l)) with Not_found -> out 2 "nf"); (match l with lazy x -> out 2 (show_i x) | exception Not_found -> ()); out 2 (show_i !n)) with x -> out 2 ("caught " ^ caught x));
    ((try out 2 (show_s !v1_2) with x -> out 2 ("caught " ^ caught x));
    (try out 2 (show_i !v2_2) with x -> out 2 ("caught " ^ caught x))))))
let () = program 2 p2

let p3 () =
let v1 : int ref = ref 3 in
let v2 : int ref = ref !v1 in
let rec f3 (n4 : int) : string = (tick ();
    (if (n4 <= 0) then "q\"uo\\te" else ((try (let v6 = (!v1 * !v2) in
    (let fin550814 () = (let v7 = (A 2) in
    ()) in match ((if (n4 <= v6) then (raise_notrace (E1 (n4 + v6))));
    (if (!v2 <= (-1)) then (raise (E1 !v1)) else ())) with () -> fin550814 () | exception e -> fin550814 (); raise e)) with E1 e8 -> out 3 (show_i (Array.make 2 e8).(0)));
    (out 3 (show_i (- (List.fold_left (fun a10 x9 -> n4) !v1 [100; 2305843009213693950; 4611686018427387903])));
    ((let rec loopi11 i11 = if i11 < 3 then (tick (); ((v1 := ((!v1 / (-9007199254740991)) - (n4 + 9007199254740994));
    (if (not (n4 = i11)) then (v1 := (match (N ((A 255), (A 100))) with A m12 -> (-2) | B (m13, m14) -> m13 | N (m15, m16) -> n4);
    (let k17 x18 = (out 3 (show_i !v2);
    (Array.make 2 !v2).(0)) in
    out 3 (show_i ((3 / i11) mod 2)))) else (let v19 = i11 in
    out 3 (show_i (List.length [5])))));
    loopi11 (i11 + 1))) in loopi11 0);
    (v2 := n4;
    (cut_s ((f3 (n4 - 2)) ^ ("q\"uo\\te" ^ "0"))))))))) in
let rec f20 (l21 : int list) (p22 : int) : int = (tick ();
    (match l21 with [] -> (if (5 <> 3) then !v2 else !v1) | h23 :: t24 -> ((f20 t24 (Array.make 1 h23).(0)) - (0 * p22)))) in
  (let v25 = (Array.make 5 (-7)).(0) in
    ((try (let f = function `Zero -> 0 | `One a26 -> (let rec go a29 = function [] -> a29 | x28 :: l -> go (v25 / 10) l in go a26 (List.rev [])) | `Two (a26, b27) -> ((fun x30 -> (Array.make 1 x30).(0)) (- a26)) | `F x when x < 0.5 -> 1 | `F x -> ftoi x in out 3 (show_l (List.map f [`Zero; `One !v1; `Two ((List.fold_left (fun a32 x31 -> (f20 [10; (-3); (-2147483648); 1152921504606846977] !v1)) (f20 [1; 10; 2] !v1) (match (A 2147483649) with A m33 -> [(-1); 0; 100; 3] | B (m34, m35) -> [] | N (m36, m37) -> [3; 2305843009213693953])), (-1152921504606846974)); `F 9007199254740993.0]))) with x -> out 3 ("caught " ^ caught x));
    ((try out 3 (show_i (f20 (List.map (fun x38 -> x38) [0]) (ftoi 1e21))) with x -> out 3 ("caught " ^ caught x));
    ((try out 3 (show_i (f20 (cut_l ([(-7)] @ [2305843009213693953; 7])) (!v1 + !v2))) with x -> out 3 ("caught " ^ caught x));
    ((try v2 := 9007199254740991 with x -> out 3 ("caught " ^ caught x));
    ((try out 3 (show_i (f20 (List.map (fun x39 -> !v2) [255; 4611686018427387903; 1]) (!v2 - !v1))) with x -> out 3 ("caught " ^ caught x));
    ((try out 3 (show_i v25) with x -> out 3 ("caught " ^ caught x));
    ((try out 3 (show_i !v1) with x -> out 3 ("caught " ^ caught x));
    (try out 3 (show_i !v2) with x -> out 3 ("caught " ^ caught x))))))))))
let () = program 3 p3

let v1_4 : int = (-4611686018427387904)
let v2_4 : int list ref = ref [255; 7; (-1); 7]
let v3_4 : float = 1e-7
let rec f4_4 (l5 : int list) (p6 : int) : int = (tick ();
    (match l5 with [] -> (p6 + 2305843009213693951) | h7 :: t8 -> (f4_4 t8 (Array.make 5 (-2)).(0))))
let rec f9_4 (n11 : int) (p12 : float) (p13 : float) (p14 : int) : float = (if (n11 <= 0) then p12 else (g10_4 (n11 - 1) (-. (1e308 *. p12)) ((v3_4 +. v3_4) +. (0.5 /. p12)) ((if true then v1_4 else n11) + (let rec go a16 = function [] -> a16 | x15 :: l -> go p14 l in go v1_4 [(-4611686018427387904); 3]))))
and g10_4 (n17 : int) (p18 : float) (p19 : float) (p20 : int) : float = (if (n17 <= 0) then p19 else (f9_4 (n17 - 1) (((-1.5) *. (-0.0)) +. (abs_float p18)) (-. (v3_4 /. v3_4)) ((3 - v1_4) + (p20 - p20))))
let p4 () = ((try (let f = function `Zero -> 0 | `One a21 -> v1_4 | `Two (a21, b22) -> (match (B (a21, ("a" ^ "Zz9"))) with A m23 -> (f4_4 [5; 3; 1; 0] a21) | B (m24, m25) -> (m24 - m24) | N (m26, m27) -> v1_4) | `F x when x < 0.5 -> 1 | `F x -> ftoi x in out 4 (show_l (List.map f [`Zero; `One v1_4; `Two ((v1_4 mod 10), ((v1_4 lsl 2) - (v1_4 mod 7))); `F v3_4]))) with x -> out 4 ("caught " ^ caught x));
    ((try out 4 (show_f (f9_4 7 (1e308 -. v3_4) (match (A 2147483649) with A m28 -> v3_4 | B (m29, m30) -> v3_4 | N (m31, m32) -> 4611686018427387904.0) (ftoi v3_4))) with x -> out 4 ("caught " ^ caught x));
    ((try (let r = ref ((v1_4 + 2) lxor (f4_4 [1] 10)) and n = ref 0 in while !n < 4 do let i33 = !n and a34 = !r in v2_4 := []; r := !r + ((a34 mod (-1)) - (1 * i33)); incr n done; for i33 = 3 downto 1 do let a34 = !r in r := !r - (i33 mod (List.fold_left (fun a36 x35 -> 10) i33 !v2_4)) done; out 4 (show_i !r)) with x -> out 4 ("caught " ^ caught x));
    ((try out 4 (show_i v1_4) with x -> out 4 ("caught " ^ caught x));
    ((try out 4 (show_l !v2_4) with x -> out 4 ("caught " ^ caught x));
    (try out 4 (show_f v3_4) with x -> out 4 ("caught " ^ caught x)))))))
let () = program 4 p4

let v1_84 : float = infinity
let v2_84 : string ref = ref "0"
let rec f3_84 (n4 : int) (p5 : int array) : int = (tick ();
    (if (n4 <= 0) then (match (B (n4, "")) with A m6 -> 3 | B (m7, m8) -> n4 | N (m9, m10) -> n4) else ((try (let fin184397 () = (v2_84 := !v2_84;
    out 84 (show_v (N ((A 3), (A 100))))) in match (let v12 = 9007199254740990 in
    p5.((imod (n4 - 10) (Array.length p5))) <- v12) with () -> fin184397 () | exception e -> fin184397 (); raise e) with (E1 _ | E2 _ | Division_by_zero | Invalid_argument _) -> v2_84 := (cut_s (("tab\tnl\n" ^ !v2_84) ^ (string_of_int n4))));
    ((let rec loopi14 i14 = if i14 < 2 then (tick (); ((let exception Xcontinuei14 in try (p5.((imod (min (-1) 7) (Array.length p5))) <- (p5.(9) - p5.((imod (-2305843009213693950) (Array.length p5))));
    (p5.((imod (n4 mod 1152921504606846975) (Array.length p5))) <- n4;
    (if (i14 <= n4) then (raise Xcontinuei14)))) with Xcontinuei14 -> ());
    loopi14 (i14 + 1))) in loopi14 0);
    (out 84 (show_v (B (((n4 * n4) / (Int.max 3 n4)), (string_of_int (n4 + n4)))));
    (f3_84 (n4 - 2) p5))))))
let f15_84 (p16 : int) (p17 : int) : float = (v1_84 /. (v1_84 +. (v1_84 -. v1_84)))
let p84 () = ((try (let a = [| ((abs_float v1_84) +. (sqrt 0.5)); (-. v1_84); 1.5 |] in let b = Array.map (fun x -> x *. v1_84) a in for i18 = 0 to 3 do (try a.(i18) <- a.(i18) +. b.(2 - i18) with Invalid_argument _ -> out 84 (show_i i18)) done; Array.iter (fun x -> out 84 (show_f x)) a; out 84 (show_f (Array.fold_left ( +. ) 0.0 b)); out 84 (show_b (a = b)); out 84 (show_i (compare a b))) with x -> out 84 ("caught " ^ caught x));
    (let v19 = ref (abs_float ((abs_float infinity) *. (2.5 -. 2.5))) in
    (let v20 = (Array.make 2 (-2305843009213693953)) in
    ((try (let f a21 = (try out 84 (show_l (List.map (fun x24 -> x24) [])) with E2 e25 -> (v19 := (float_of_int a21);
    (if (e25 = "") then (raise (E2 (string_of_int a21))) else ()))); fun b22 c23 -> a21 in let h = f ((7 - 255) - ((-1) - 2)) in let k = h (List.fold_left (fun a27 x26 -> (x26 * 3)) (f3_84 3 v20) ((-3) :: [(-3); 100; 1; (-3)])) in out 84 (show_i (k 1 + k 2)); let o ?(w = (ftoi (!v19 /. 0.1))) ~z a21 = z in out 84 (show_i (o ~z:((5 land 9007199254740994) mod v20.((imod 4611686018427387902 (Array.length v20)))) v20.((imod (List.fold_left (fun a29 x28 -> a29) 100 [3]) (Array.length v20))))); out 84 (show_i (o ~w:3 5 ~z:4)); let ap g x = g x in out 84 (show_i (ap f 1 2 3)); out 84 (show_i (ap h 2 3))) with x -> out 84 ("caught " ^ caught x));
    ((try out 84 (show_i (f3_84 4 v20)) with x -> out 84 ("caught " ^ caught x));
    ((try out 84 (show_f !v19) with x -> out 84 ("caught " ^ caught x));
    ((try out 84 (show_a v20) with x -> out 84 ("caught " ^ caught x));
    ((try out 84 (show_f v1_84) with x -> out 84 ("caught " ^ caught x));
    (try out 84 (show_s !v2_84) with x -> out 84 ("caught " ^ caught x))))))))))
let () = program 84 p84

let v1_102 : string = "Zz9"
let v2_102 : string ref = ref v1_102
let v3_102 : string = ""
let rec f4_102 (n5 : int) (p6 : int array) (p7 : string) : int = (let exception Xret0_n5 of int in try (tick ();
    (if (n5 <= 0) then (n5 - n5) else ((try out 102 (show_i n5) with E2 e9 -> (let v10 = (if ((-7) > n5) then [(-2)] else []) in
    ()));
    ((let rec loopi11 i11 = if i11 < 1 then (tick (); (((try (if ((0 <> i11) && (i11 <= n5)) then (raise (Xret0_n5 ((fun x12 -> i11) i11)))) with E1 e13 -> (let v14 = 5e-324 in
    (let v15 = [3; 4611686018427387903; 0] in
    ())));
    (if (0.0 = nan) then (raise (E1 (i11 - i11))) else ()));
    loopi11 (i11 + 1))) in loopi11 0);
    ((let rec loopi16 i16 = if i16 < 1 then (tick (); ((let rec loopi17 i17 = if i17 < 4 then (tick (); (v2_102 := "Zz9";
    (p6.((imod ((fun x18 -> n5) i16) (Array.length p6))) <- (String.length ("Zz9" ^ "0"));
    loopi17 (i17 + 1)))) in loopi17 0);
    loopi16 (i16 + 1))) in loopi16 0);
    ((n5 + n5) - (f4_102 (n5 - 2) p6 (cut_s (v3_102 ^ ""))))))))) with Xret0_n5 r -> r)
let rec f19_102 (l20 : int list) (p21 : int) : int list = (tick ();
    (match l20 with [] -> (List.filter (fun x24 -> ((-2147483647) <> 2)) [(-1)]) | h22 :: t23 -> (cut_l ((ftoi nan) :: (f19_102 t23 (f4_102 0 (Array.make 4 p21) v3_102))))))
let p102 () = ((try (let r = (try (try Fun.protect ~finally:(fun () -> (try (let v27 = ref (fun x26 -> x26) in
    v27 := (fun x28 -> ((if (1152921504606846978 < x28) then x28 else x28) / (x28 * 1152921504606846976)))) with (E1 _ | E2 _ | Division_by_zero | Invalid_argument _) -> (out 102 (show_b (!v2_102 = v3_102));
    (let v30 = 1 in
    ()))); out 102 "fin") (fun () -> let x25 = perform (Ask ((fun x31 -> (- 255)) ((fun x32 -> x32) (-2)))) in (match (A 0) with A m33 -> (f4_102 4 (Array.make 2 7) v1_102) | B (m34, m35) -> (List.length [5; 100]) | N (m36, m37) -> x25)) with Division_by_zero -> perform (Ask 1)) with effect (Ask n), k -> if n land 1 = 0 then continue k (n / 2) else discontinue k (E1 n)) in out 102 (show_i r)) with x -> out 102 ("caught " ^ caught x));
    (let v38 = 7 in
    ((try out 102 (show_i (f4_102 2 (Array.make 5 255) !v2_102)) with x -> out 102 ("caught " ^ caught x));
    ((try (let n = ref 0 in let l = lazy (incr n; if !n < 2 && ((Array.make 3 v38).(9) <> (v38 + 100)) then raise Not_found; ((v38 * v38) - (v38 + v38))) in (try out 102 (show_i (Lazy.force l)) with Not_found -> out 102 "nf"); (try out 102 (show_i (Lazy.force l)) with Not_found -> out 102 "nf"); (match l with lazy x -> out 102 (show_i x) | exception Not_found -> ()); out 102 (show_i !n)) with x -> out 102 ("caught " ^ caught x));
    ((try (if (0 <> 9007199254740991) then (raise_notrace (E2 (v1_102 ^ v3_102))) else ()) with x -> out 102 ("caught " ^ caught x));
    ((try (let n = ref 0 in let l = List.sort (fun a39 b40 -> incr n; if !n > 6 && (((a39 <= v38) && (b40 > 100)) || (false || (v38 <= b40))) then raise (E1 !n); compare b40 a39) ((v38 :: [2]) @ [4; -1; 9; 4611686018427387903]) in out 102 (show_l l); let t = Array.of_list l in Array.sort compare t; out 102 (show_a t); out 102 (show_l (List.concat_map (fun a39 -> [a39; ((v38 lxor v38) / (a39 lor a39))]) l))) with x -> out 102 ("caught " ^ caught x));
    ((try out 102 (show_i v38) with x -> out 102 ("caught " ^ caught x));
    ((try out 102 (show_s v1_102) with x -> out 102 ("caught " ^ caught x));
    ((try out 102 (show_s !v2_102) with x -> out 102 ("caught " ^ caught x));
    (try out 102 (show_s v3_102) with x -> out 102 ("caught " ^ caught x)))))))))))
let () = program 102 p102

let v1_186 : int ref = ref (-9007199254740992)
let v2_186 : float ref = ref 5e-324
let v3_186 : int list ref = ref [3; 0; (-1)]
let rec f4_186 (n6 : int) (p7 : int) : int = (if (n6 <= 0) then p7 else (if ((neg_infinity -. !v2_186) < (match (A 7) with A m8 -> !v2_186 | B (m9, m10) -> !v2_186 | N (m11, m12) -> neg_infinity)) then (f4_186 (n6 - 1) ((max 5 n6) - (Array.make 4 n6).(0))) else (g5_186 (n6 - 1) (Array.length (Array.make 1 n6)))))
and g5_186 (n13 : int) (p14 : int) : int = (if (n13 <= 0) then p14 else (if ((n13 <= n13) || (!v2_186 <= !v2_186)) then (f4_186 (n13 - 1) (Array.make 2 p14).(0)) else (f4_186 (n13 - 1) (((-1152921504606846977) * !v1_186) - p14))))
let rec f15_186 (l16 : int list) (p17 : int) : int = (tick ();
    (match l16 with [] -> (let rec go a21 = function [] -> a21 | x20 :: l -> go !v1_186 l in go 100 !v3_186) | h18 :: t19 -> ((1152921504606846974 / (-9007199254740991)) + (f15_186 t19 (f4_186 150 p17)))))
let rec f22_186 (n23 : int) (p24 : int) : float = (tick ();
    (if (n23 <= 0) then (if (5 = 7) then 3.0 else !v2_186) else ((if (not ((n23 < (-2305843009213693951)) || (p24 = p24))) then (let v27 = (fun x26 -> (if (!v1_186 < !v1_186) then p24 else p24)) in
    ((let fin299103 () = out 186 (show_i (Array.make 2 p24).(0)) in match ((if (p24 <> p24) then (raise (E2 (string_of_int p24))));
    (v3_186 := (cut_l ((-2305843009213693950) :: !v3_186));
    out 186 (show_i (Array.make 1 n23).(0)))) with () -> fin299103 () | exception e -> fin299103 (); raise e);
    (let rec loopi28 i28 = if i28 < 1 then (tick (); ((let v29 = [2147483648; 255] in
    (out 186 (show_i ((Array.make 2 !v1_186).(0) + (Array.make 5 255).(0)));
    (let v30 = p24 in
    ())));
    loopi28 (i28 + 1))) in loopi28 0))) else ());
    (!v2_186 +. (f22_186 (n23 - 1) (1152921504606846974 / 3))))))
let rec f31_186 (n33 : int) (p34 : int) : int = (if (n33 <= 0) then p34 else (g32_186 (n33 - 1) (match (N ((A !v1_186), (N ((A 10), (A 3))))) with A m35 -> (5 - (-4611686018427387904)) | B (m36, m37) -> (List.fold_left (fun a41 x40 -> !v1_186) n33 !v3_186) | N (m38, m39) -> n33)))
and g32_186 (n42 : int) (p43 : int) : int = (if (n42 <= 0) then p43 else (if ((-1) <> !v1_186) then (g32_186 (n42 - 1) ((!v1_186 mod n42) + (n42 land n42))) else (f31_186 (n42 - 1) (-9007199254740993))))
let p186 () = ((try (let s = ref 0 in let r = (match (let x45 = perform (Ask (f4_186 150 !v1_186)) in (let v46 = (cut_v (N ((A 4611686018427387902), (A 2305843009213693954)))) in
    ()); perform (Tell x45); x45 + perform (Ask (((fun x47 -> x45) !v1_186) + (match (A !v1_186) with A m48 -> !v1_186 | B (m49, m50) -> m49 | N (m51, m52) -> x45)))) with v -> v + !s | exception E1 n44 -> (Array.length (Array.make 5 !v1_186)) | effect (Ask n44), k -> if ((2 * n44) <> (if (!v1_186 = (-2147483646)) then n44 else !v1_186)) then continue k (let rec go a54 = function [] -> a54 | x53 :: l -> go !v1_186 l in go (f31_186 7 n44) ([7; 10] @ !v3_186)) else (try continue k n44 with Not_found -> 7) | effect (Tell n44), k -> s := !s + n44; if (((n44 <= !v1_186) && (n44 = n44)) || (n44 < !v1_186)) then continue k () else discontinue k (E1 (-1))) in out 186 (show_i r); out 186 (show_i !s)) with x -> out 186 ("caught " ^ caught x));
    ((try (let f = function `Zero -> 0 | `One a55 -> ((f31_186 60 7) + (if true then !v1_186 else !v1_186)) | `Two (a55, b56) -> ((Array.make 4 b56).(0) lsl 1) | `F x when x < 0.5 -> 1 | `F x -> ftoi x in out 186 (show_l (List.map f [`Zero; `One (Array.make 3 !v1_186).(0); `Two ((ftoi (!v2_186 *. !v2_186)), ((!v1_186 - !v1_186) / (255 + !v1_186))); `F ((!v2_186 -. !v2_186) /. (-. 3.0))]))) with x -> out 186 ("caught " ^ caught x));
    ((try (let rec loopi57 i57 = if i57 < 1 then (tick (); ((let fin557803 () = (if ((!v1_186 * i57) = (f31_186 0 !v1_186)) then (let v60 = i57 in
    out 186 (show_i ((Array.make 2 i57).(0) + (i57 + i57)))) else (let v61 = !v1_186 in
    (out 186 (show_l (List.map (fun x62 -> v61) [(-2)]));
    (v1_186 := (f4_186 3000 i57);
    (let v63 = !v1_186 in
    ()))))) in match (let v58 = ref !v2_186 in
    ((if (i57 = (- i57)) then out 186 (show_s ("" ^ "Zz9")) else ());
    (match (out 186 (show_s (string_of_int i57));
    v2_186 := (!v58 -. !v58)) with () -> () | exception E1 e59 -> v58 := (if (e59 > i57) then !v58 else !v58)))) with () -> fin557803 () | exception e -> fin557803 (); raise e);
    loopi57 (i57 + 1))) in loopi57 0) with x -> out 186 ("caught " ^ caught x));
    ((try (let r = ref ((fun x66 -> !v1_186) (!v1_186 + !v1_186)) and n = ref 0 in while !n < 4 do let i64 = !n and a65 = !r in (if (if true then (!v1_186 < i64) else (i64 <= !v1_186)) then (raise_notrace (E1 (a65 lxor !v1_186))) else ()); r := !r + (match (B ((a65 lsl 40), ("a" ^ "xyz"))) with A m67 -> (if ((-2) <> m67) then m67 else i64) | B (m68, m69) -> (!v1_186 land 2) | N (m70, m71) -> !v1_186); incr n done; for i64 = 3 downto 1 do let a65 = !r in r := !r - ((match (N ((A 3), (A 7))) with A m72 -> m72 | B (m73, m74) -> !v1_186 | N (m75, m76) -> i64) - (f15_186 !v3_186 a65)) done; out 186 (show_i !r)) with x -> out 186 ("caught " ^ caught x));
    ((try (let module R = struct type t = { mutable x : int; y : float; f : int -> int } type fr = { mutable u : float; w : float } end in let r = { R.x = (Array.make 5 !v1_186).(9); y = (sqrt (1e21 -. !v2_186)); f = (fun a77 -> (a77 lor (f31_186 7 9007199254740994))) } in let q = { r with R.x = r.f r.x } in r.x <- r.x + 1; q.x <- q.x - r.x; let z = { R.u = r.y; w = ((-. !v2_186) -. !v2_186) } in z.u <- z.u +. z.w; let z2 = { z with w = z.u } in out 186 (show_l [r.x; q.x; q.f 2]); out 186 (show_f z.u); out 186 (show_b (z = z2 || compare z z2 < 0)); out 186 (show_f z2.w)) with x -> out 186 ("caught " ^ caught x));
    ((try (let module G = struct type t = Done | Next of int * (unit, t) continuation end in let start f = match f () with () -> G.Done | effect (Tell n), k -> G.Next (n, k) in let rec pull acc = function G.Done -> acc | G.Next (n, k) -> out 186 (show_i n); pull (acc - n) (if n = 7 then (try discontinue k Not_found with Not_found -> G.Done) else continue k ()) in out 186 (show_i (pull ((-7) lsl 31) (start (fun () -> try List.iter (fun x78 -> (let v81 = (List.filter (fun x80 -> (!v1_186 < x80)) [5; 1152921504606846975; 9007199254740992]) in
    ()); perform (Tell ((if (!v1_186 <> x78) then x78 else (-2305843009213693952)) lor (match (B (!v1_186, "")) with A m82 -> 4611686018427387902 | B (m83, m84) -> m83 | N (m85, m86) -> !v1_186))); let y79 = x78 + 1 in if (not (x78 = !v1_186)) then perform (Tell y79)) (List.rev (if (1 < !v1_186) then !v3_186 else !v3_186)) with E1 x78 -> perform (Tell x78)))))) with x -> out 186 ("caught " ^ caught x));
    ((try out 186 (show_i !v1_186) with x -> out 186 ("caught " ^ caught x));
    ((try out 186 (show_f !v2_186) with x -> out 186 ("caught " ^ caught x));
    (try out 186 (show_l !v3_186) with x -> out 186 ("caught " ^ caught x))))))))))
let () = program 186 p186

let v1_187 : int = 100
let f2_187 (p3 : int) (p4 : (int -> int)) : int list = (List.rev [255; 255])
let rec f5_187 (l6 : int list) (p7 : int) : int list = (tick ();
    (match l6 with [] -> (v1_187 :: []) | h8 :: t9 -> (cut_l ((if ((v1_187 <> v1_187) && (h8 <> v1_187)) then (p7 + p7) else (Array.make 4 h8).(0)) :: (f5_187 t9 p7)))))
let rec f10_187 (n12 : int) (p13 : int) : int = (if (n12 <= 0) then p13 else (if ((nan -. 1e-7) = (3.0 *. 0.0)) then (f10_187 (n12 - 1) (min ((fun x14 -> 5) v1_187) (n12 - v1_187))) else (g11_187 (n12 - 1) ((fun x15 -> (n12 / p13)) ((-9007199254740991) mod v1_187)))))
and g11_187 (n16 : int) (p17 : int) : int = (if (n16 <= 0) then p17 else (f10_187 (n16 - 1) (3 * (p17 * n16))))
let p187 () = ((try (let r = (try (try Fun.protect ~finally:(fun () -> (let v19 = (if (9007199254740993 > 0) then (-1.5) else 4611686018427387904.0) in
    ()); out 187 "fin") (fun () -> let x18 = perform (Ask ((v1_187 - 100) - (v1_187 + v1_187))) in (5 lxor (x18 mod 1152921504606846974))) with Division_by_zero -> perform (Ask 1)) with effect (Ask n), k -> if n land 1 = 0 then continue k (n / 2) else discontinue k (E1 n)) in out 187 (show_i r)) with x -> out 187 ("caught " ^ caught x));
    ((try (let a20 = (List.fold_left (fun a23 x22 -> (a23 - (-1))) v1_187 (List.rev [])) and b21 = (ftoi 9007199254740993.0) in out 187 (show_l [max_int + a20; min_int - b21; abs a20; a20 * b21; a20 lsr 1; lnot b21; compare a20 b21; succ a20; pred b21]); out 187 (Int64.to_string (Int64.mul (Int64.of_int a20) (Int64.add (Int64.of_int b21) 9007199254740993L))); out 187 (Int32.to_string (Int32.add (Int32.of_int a20) (Int32.shift_left (Int32.of_int b21) 7))); out 187 (Printf.sprintf "%d %x %5d|%-4d|%s" a20 b21 (Int64.to_int (Int64.shift_right (Int64.of_int b21) 3)) (Nativeint.to_int (Nativeint.neg (Nativeint.of_int a20))) (Int64.to_string (Int64.div Int64.min_int (Int64.of_int b21)))); out 187 (show_b (Int64.equal (Int64.of_int a20) (Int64.of_int b21) || Int32.compare (Int32.of_int a20) 5l > 0)); out 187 (show_i (Int64.to_int (Int64.of_float (float_of_int (a20 asr 12)))))) with x -> out 187 ("caught " ^ caught x));
    ((try (let module F (X : sig val n : int val f : int -> int end) = struct let n = ref X.n let f a24 = incr n; X.f (a24 + !n) end in let module A = F (struct let n = (f10_187 3000 v1_187) let f a24 = ((if (a24 < v1_187) then v1_187 else a24) - (a24 land a24)) end) in let module B = F (struct let n = 3 let f = A.f end) in out 187 (show_l [B.f 1; A.f 2; !B.n; !A.n])) with x -> out 187 ("caught " ^ caught x));
    (try out 187 (show_i v1_187) with x -> out 187 ("caught " ^ caught x)))))
let () = program 187 p187

let v1_207 : float ref = ref neg_infinity
let v2_207 : string ref = ref "0"
let v3_207 : int list ref = ref [2; (-1); 10; 0]
let rec f4_207 (n6 : int) (p7 : int) : int = (if (n6 <= 0) then p7 else (if (p7 <= ((-4611686018427387904) asr 61)) then (f4_207 (n6 - 1) (if (n6 <= p7) then (p7 * n6) else (n6 / (-1)))) else (g5_207 (n6 - 1) (Array.make 5 n6).(0))))
and g5_207 (n8 : int) (p9 : int) : int = (if (n8 <= 0) then p9 else (if ((p9 + p9) > (- 2147483646)) then (f4_207 (n8 - 1) (n8 lxor (n8 * n8))) else (f4_207 (n8 - 1) ((n8 / p9) - (List.fold_left (fun a11 x10 -> 0) p9 !v3_207)))))
let f12_207 () : int list = (let exception Xret0_253 of int list in try ((let rec loopi16 i16 = if i16 < 5 then (tick (); (let v17 = (cut_v (N ((A 10), (A 10)))) in
    (let v18 = (!v1_207 -. !v1_207) in
    ((let rec loopi19 i19 = if i19 < 3 then (tick (); (let v20 = !v1_207 in
    (v1_207 := (-. !v1_207);
    (v3_207 := (cut_l (!v3_207 @ !v3_207));
    (if ((i19 <= (-2)) || (1152921504606846976 > i19)) then (raise (Xret0_253 [i19; i19; i19; i19])) else loopi19 (i19 + 1)))))) in loopi19 0);
    (v3_207 := (cut_l (List.map (fun x21 -> (x21 - i16)) (i16 :: !v3_207)));
    loopi16 (i16 + 1)))))) in loopi16 0);
    ((if (2 <> 255) then out 207 (show_i (2305843009213693953 * ((-2) mod 7))) else ((try (let k22 x23 = (out 207 (show_i x23);
    (match (A x23) with A m24 -> (let rec go a30 = function [] -> a30 | x29 :: l -> go a30 l in go m24 !v3_207) | B (m25, m26) -> (if (m25 <> m25) then x23 else m25) | N (m27, m28) -> x23)) in
    (let v31 = 100 in
    (let v32 = v31 in
    v1_207 := 0.1))) with E1 e33 -> (let v34 = !v1_207 in
    ()));
    (v2_207 := (string_of_int ((fun x35 -> x35) 2147483650));
    (let v36 = (10 lor 0) in
    ()))));
    (List.filter (fun x37 -> (x37 > x37)) [7; 2305843009213693950; (-3)]))) with Xret0_253 r -> r)
let f38_207 (p39 : int) (p40 : (int -> int)) (p41 : string) : bool = (((p39 + p39) / ((-1152921504606846975) - p39)) > (if (false || (p39 > p39)) then (1152921504606846977 + 2147483648) else (p39 / p39)))
let p207 () = ((try (let o = object (self) val mutable x = (f4_207 7 (-1)) method get = x method add a42 = x <- x + a42; self#hook a42 method hook a42 = if a42 > 0 then self#add (a42 / 2 - 1) else (if ((a42 = a42) || (a42 <> a42)) then (raise_notrace (E2 (!v2_207 ^ ""))) else ()) end in o#add (9); out 207 (show_i o#get); (try o#add (1 * 10) with Stack_overflow -> ()); out 207 (show_i o#get)) with x -> out 207 ("caught " ^ caught x));
    ((try out 207 (show_b (f38_207 (f4_207 0 (-7)) (fun x43 -> (f4_207 3000 (-9007199254740994))) (cut_s (!v2_207 ^ !v2_207)))) with x -> out 207 ("caught " ^ caught x));
    ((try out 207 (show_b (f38_207 (if true then (-9007199254740991) else 2147483648) (fun x44 -> x44) "tab\tnl\n")) with x -> out 207 ("caught " ^ caught x));
    ((try (let f l o = match l, o with (a45 :: (b46 :: _ as t), Some 0) when ((b46 - b46) <> b46) -> (f4_207 7 a45) | (([a45] | [_; a45]), _) -> ((fun x47 -> (x47 + a45)) ((fun x48 -> x48) a45)) | (a45 :: _, Some b46) -> (Array.make 5 1).(0) | ([], None) -> 0 | ([] | _ :: _), _ -> 1 in out 207 (show_l [f ((f12_207 ()) @ (List.rev !v3_207)) None; f (List.rev (List.map (fun x49 -> x49) !v3_207)) (Some 0); f [1; 7; 100] (Some (((-3) - (-3)) * ((-7) / 7)))])) with x -> out 207 ("caught " ^ caught x));
    ((try (let a50 = ((!v2_207 ^ !v2_207) ^ !v2_207) in let b = Bytes.of_string (a50 ^ "ab") in Bytes.set b 0 'Z'; Bytes.unsafe_set b 1 (Char.chr ((((-2) / (-7)) mod (-1)) land 127)); out 207 (show_s (Bytes.to_string b)); out 207 (show_i (compare a50 ((string_of_int (-1)) ^ (!v2_207 ^ !v2_207)))); (match String.index_opt a50 'a' with Some i -> out 207 (show_i i) | None -> ()); out 207 (show_s (String.sub a50 (10 + (-7)) 1))) with x -> out 207 ("caught " ^ caught x));
    ((try out 207 (show_i (f4_207 3000 (5 lsl 32))) with x -> out 207 ("caught " ^ caught x));
    ((try out 207 (show_f !v1_207) with x -> out 207 ("caught " ^ caught x));
    ((try out 207 (show_s !v2_207) with x -> out 207 ("caught " ^ caught x));
    (try out 207 (show_l !v3_207) with x -> out 207 ("caught " ^ caught x))))))))))
let () = program 207 p207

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
