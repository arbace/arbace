{-# LANGUAGE GHC2021, DataKinds, TypeFamilies, UndecidableInstances, AllowAmbiguousTypes #-}
-- hsi-partial-sig-1230: the kinds that a context and a right-hand side imply through the module's own type families: a closed family
-- whose kind its equations alone say, one with a kind variable, an associated one. The expected output is GHC 9.14.1's
module Main (main) where
import Data.Kind
import Data.Proxy
import GHC.TypeLits
type family H a where { H 1 = "one"; H a = "nat" }
type family K a where { K "k" = "kay"; K a = "sym" }
type family F (a :: k) :: Symbol
type instance F a = H a
type instance F a = K a
class Nm a where { type T a :: Symbol; nm :: Proxy a -> String }
instance KnownNat a => Nm a where { type T a = AppendSymbol "n" (Sh a); nm x = "nat" ++ show (natVal x) }
instance KnownSymbol a => Nm a where { type T a = AppendSymbol "s" a; nm x = symbolVal x }
type family Sh (a :: Nat) :: Symbol where { Sh 3 = "three"; Sh a = "?" }
class R a b where r :: Proxy a -> Proxy b -> String
instance (KnownNat a, KnownSymbol b) => R a b where r a b = show (natVal a) ++ symbolVal b
instance (KnownSymbol a, KnownNat b) => R a b where r a b = symbolVal a ++ show (natVal b)
instance (KnownNat a, Show b) => R a b where r a _ = show (natVal a) ++ "ty"
type family All (c :: k -> Constraint) (xs :: [k]) :: Constraint where { All c '[] = (); All c (x : xs) = (c x, All c xs) }
class Cs xs where cs :: Proxy xs -> String
instance All KnownNat xs => Cs xs where cs _ = "nats"
instance All KnownSymbol xs => Cs xs where cs _ = "syms"
main :: IO ()
main = do
  putStrLn (symbolVal (Proxy @(F 1)) ++ symbolVal (Proxy @(F 2)) ++ symbolVal (Proxy @(F "k")) ++ symbolVal (Proxy @(F "z")))
  putStrLn (nm (Proxy @3) ++ nm (Proxy @"q") ++ symbolVal (Proxy @(T 3)) ++ symbolVal (Proxy @(T "v")))
  putStrLn (r (Proxy @1) (Proxy @"a") ++ r (Proxy @"b") (Proxy @2) ++ r (Proxy @3) (Proxy @Int))
  putStrLn (cs (Proxy @'[1, 2]) ++ cs (Proxy @'["x"]))
