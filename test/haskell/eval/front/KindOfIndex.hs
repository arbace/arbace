{-# LANGUAGE GADTs, TypeApplications, PolyKinds, DataKinds, TypeFamilies, UndecidableInstances, FlexibleContexts, ScopedTypeVariables, StandaloneKindSignatures, PatternSynonyms #-}
-- haskell-join-1224: a GADT match whose index is a kind (GHC.Internal.Data.Dynamic's dynApply), instances apart in kind alone
module Main where
import Type.Reflection
import Data.Kind (Type)
import GHC.TypeLits
import Data.Proxy
data Dyn where Dyn :: TypeRep a -> a -> Dyn
app :: Dyn -> Dyn -> Maybe Dyn
app (Dyn tr x) (Dyn ta y)
  | Just HRefl <- ta `eqTypeRep` tr
  , Just HRefl <- typeRep @Type `eqTypeRep` typeRepKind tr
  = Just (Dyn tr y)
app _ _ = Nothing
type Cmp :: k -> k -> Ordering
type family Cmp (a :: k) (b :: k) :: Ordering
type instance Cmp (a :: Natural) b = CmpNat a b
type instance Cmp (a :: Symbol) b = CmpSymbol a b
type instance Cmp (a :: Char) b = CmpChar a b
type family Nm (a :: k) :: Symbol
type instance Nm (a :: Natural) = "nat"
type instance Nm (a :: Type) = "type"
type instance Nm 'True = "true"
type instance Nm (p :: Type -> Type) = "con"
class O (o :: Ordering) where o :: Proxy o -> String
instance O 'LT where o _ = "LT"
instance O 'EQ where o _ = "EQ"
instance O 'GT where o _ = "GT"
main :: IO ()
main = do
  case app (Dyn typeRep (3 :: Int)) (Dyn typeRep (4 :: Int)) of
    Just (Dyn t v) | Just HRefl <- eqTypeRep t (typeRep @Int) -> print v
    _ -> putStrLn "no"
  putStrLn (o (Proxy @(Cmp 1 2)) ++ o (Proxy @(Cmp "b" "a")) ++ o (Proxy @(Cmp 'c' 'c')))
  putStrLn (symbolVal (Proxy @(Nm 3)) ++ symbolVal (Proxy @(Nm Int)) ++ symbolVal (Proxy @(Nm 'True)) ++ symbolVal (Proxy @(Nm Maybe)))
