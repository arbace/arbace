class type ['a, 'b] ops = object method eval : 'b -> 'a end
type var = [`Var of string]
class ['a] var_ops = object (self : ('a, var) #ops)
  constraint 'a = [> var]
  method eval (#var as v) = v
end
type 'a lambda = [`Var of string | `Abs of string * 'a]
class ['a] lambda_ops (ops : ('a, 'a) #ops Lazy.t) =
  let var : 'a var_ops = new var_ops in
  object (self : ('a, 'a lambda) #ops)
    constraint 'a = [> 'a lambda]
    method eval = function
        #var as v -> var#eval v
      | `Abs (s, t) -> `Abs (s, (Lazy.force ops)#eval t)
  end
type 'a expr = ['a lambda | `Num of int | `Neg of 'a]
class ['a] expr_ops (ops : ('a, 'a) #ops Lazy.t) =
  let lambda = new lambda_ops ops in
  object (self : ('a, 'a expr) #ops)
    constraint 'a = [> 'a expr]
    method eval = function
        #lambda as x -> lambda#eval x
      | `Neg e -> (match (Lazy.force ops)#eval e with `Num m -> `Num (- m) | e -> `Neg e)
      | `Num _ as e -> e
  end
let lazy_fix make = let rec obj () = make (lazy (obj ()) : _ Lazy.t) in obj ()
type t1 = t1 lambda
type t2 = t2 expr
let l = lazy_fix (new lambda_ops)
let e = lazy_fix (new expr_ops)
type 'a lexpr = ['a expr | `Str of string]
class ['a] lexpr_ops (ops : ('a, 'a) #ops Lazy.t) =
  let expr = new expr_ops ops in
  object (self : ('a, 'a lexpr) #ops)
    constraint 'a = [> 'a lexpr]
    method eval = function
        #expr as x -> expr#eval x
      | `Str _ as x -> x
  end
type t3 = t3 lexpr
let x = lazy_fix (new lexpr_ops)
let () = match l#eval (`Var "x"), e#eval (`Neg (`Num 1)), x#eval (`Neg (`Str "y")) with
  | `Var s, `Num n, `Neg (`Str y) -> Printf.printf "%s %d %s\n" s n y
  | _ -> ()
