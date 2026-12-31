{-# LANGUAGE GHC2021, DataKinds, TypeFamilies, UndecidableInstances, UndecidableSuperClasses, AllowAmbiguousTypes #-}
-- hsi-partial-sig-1230: ContextKinds' module: instances and equations whose variables' kinds are written nowhere; the contexts, the
-- superclasses and the right-hand sides imply them
module Own.Contexts where
import Data.Proxy
import GHC.TypeLits
-- a class of any kind, its instances told apart by their contexts
class C a where cl :: Proxy a -> String
instance KnownNat a => C a where cl p = "nat " ++ show (natVal p) ++ e p
instance KnownSymbol a => C a where cl p = "sym " ++ symbolVal p ++ e p
instance Monad a => C a where cl p = "monad" ++ e p
-- written kinds, for the uses above: a method's variable has the kind its instance's context implies
class E a where e :: Proxy a -> String
instance E (a :: Natural) where e _ = "/N"
instance E (a :: Symbol) where e _ = "/S"
instance E (a :: Bool) where e _ = "/B"
instance E (f :: k -> r) where e _ = "/F"
-- a superclass's kind, a class without methods, one whose methods do not say the kind, an equality
class KnownNat a => Small a
instance Small 3
class Tag (a :: Bool)
instance Tag 'True
class Mark (a :: Symbol) where mark :: Proxy a -> Int
instance Mark "m" where mark _ = 7
class D a where d :: Proxy a -> String
instance Small a => D a where d p = "small" ++ e p
instance Tag a => D a where d p = "tag" ++ e p
instance Mark a => D a where d p = "mark" ++ show (mark p) ++ e p
class Q a where q :: Proxy a -> String
instance (a ~ b, b ~ 4) => Q a where q p = "four" ++ e p
instance (a ~ "q") => Q a where q p = symbolVal p ++ e p
-- below the head's own argument
class P a where p :: a -> String
instance KnownNat a => P (Proxy a) where p x = show (natVal x)
instance KnownSymbol a => P (Proxy a) where p x = symbolVal x
-- a family's equation: its right-hand side
type family N (a :: Natural) :: Symbol where { N 3 = "three"; N a = "number" }
type family F (a :: k) :: Symbol
type instance F a = N a
type instance F a = AppendSymbol a "!"
