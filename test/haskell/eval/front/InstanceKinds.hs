{-# LANGUAGE PolyKinds, DataKinds, FunctionalDependencies, FlexibleInstances, UndecidableInstances, ScopedTypeVariables, TypeApplications, AllowAmbiguousTypes #-}
-- haskell-join-1224: instances of a class and its functional dependency apart in kind alone
module Main where
import GHC.TypeLits
import Data.Proxy
import Data.Kind
class Nm (a :: k) (s :: Symbol) | a -> s
instance Nm (a :: Natural) "nat"
instance Nm (a :: Symbol) "sym"
instance Nm (a :: Type) "type"
nm :: forall a s. (Nm a s, KnownSymbol s) => Proxy a -> String
nm _ = symbolVal (Proxy :: Proxy s)
class K (a :: k) where k :: Proxy a -> String
instance K (a :: Natural) where k _ = "n"
instance K (a :: Symbol) where k _ = "s"
instance K (f :: Type -> Type) where k _ = "f"
main :: IO ()
main = do
  putStrLn (nm (Proxy @3) ++ nm (Proxy @"x") ++ nm (Proxy @Int))
  putStrLn (k (Proxy @3) ++ k (Proxy @"x") ++ k (Proxy @Maybe))
