(* an object of a class whose parameter is its own type has the class's methods alone *)
class ['self] it = object (self : 'self) method go = 1 method me = self end
let _ : string = (new it)#me#go
