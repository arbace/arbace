{-# LANGUAGE TypeFamilies, PolyKinds, DataKinds, UndecidableInstances, FlexibleContexts #-}
-- haskell-join-1224: a kind variable that a type variable's kind fixes (GHC.Internal.Generics' fromSing)
module Main where
import Data.Kind
import Data.Proxy
import GHC.TypeLits
data family Sing (a :: k)
data instance Sing (a :: Bool) = STrue | SFalse
newtype instance Sing (a :: Ordering) = SO Ordering
class SingKind k where
  type Demote k :: Type
  fromSing :: Sing (a :: k) -> Demote k
instance SingKind Bool where
  type Demote Bool = Bool
  fromSing STrue = True
  fromSing SFalse = False
instance SingKind Ordering where
  type Demote Ordering = Ordering
  fromSing (SO o) = o
main :: IO ()
main = print (case (STrue, SO LT) of (STrue, SO o) -> o; _ -> GT)
