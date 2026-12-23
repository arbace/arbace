(* a class whose parameter is its own type (ppx visitors' shape): an object of it has the type 'a it as 'a *)
class ['self] it = object (self : 'self) method go = 1 method two = self#go end
let x = new it
let y : int = x#two
class ['self] sub = object (self : 'self) inherit ['self] it method z = self#two end
let z : int = (new sub)#z
class virtual ['self] iter = object (self : 'self) method virtual visit : 'env. 'env -> unit end
class ['self] all = object (_ : 'self) inherit ['self] iter method visit : 'env. 'env -> unit = fun _ -> () end
let () = (new all)#visit 1; (new all)#visit "a"
let l = [new it; new it]
class ['self] me = object (self : 'self) inherit ['self] it method me = self method copy = {< >} end
let c = [(new me)#me; new me; (new me)#copy#me]
let g : int = (new me)#me#copy#go
let d = (new me :> _ it)
let f x = (x : 'a it as 'a)#go
let e : int = f (new it)
