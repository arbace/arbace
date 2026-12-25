{-# LANGUAGE TypeFamilies, PolyKinds, DataKinds, UndecidableInstances, ScopedTypeVariables, TypeApplications, AllowAmbiguousTypes, FlexibleContexts #-}
-- haskell-join-1224: a family's equations are chosen by the kind too (GHC.Internal.Data.Type.Ord's Compare)
module Main where
import Data.Kind
import Data.Proxy
import GHC.TypeLits
type family Nm (a :: k) :: Symbol where
  Nm (a :: Natural) = "nat"
  Nm (a :: Symbol) = "sym"
  Nm Int = "Int"
  Nm (a :: Type) = "type"
  Nm (f :: Type -> Type) = "con"
nm :: forall {k} (a :: k). KnownSymbol (Nm a) => String
nm = symbolVal (Proxy @(Nm a))
type family Op (a :: k) :: Type
type instance Op (a :: Symbol) = Bool
type instance Op (a :: Natural) = Int
type instance Op (a :: Type) = [a]
v :: forall (a :: Natural). Proxy a -> Op a
v _ = 3
w :: forall (s :: Symbol). Proxy s -> Op s
w _ = True
u :: a -> Op a
u x = [x]
main :: IO ()
main = do
  putStrLn (nm @3 ++ nm @"x" ++ nm @Int ++ nm @Bool ++ nm @Maybe)
  print (v (Proxy @4), w (Proxy @"s"), u 'c', (4 :: Op 5, False :: Op "z"))
