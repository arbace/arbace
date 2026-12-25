{-# LANGUAGE TypeFamilies, GADTs, PolyKinds, DataKinds, FunctionalDependencies, FlexibleInstances, StandaloneKindSignatures #-}
-- haskell-join-1224: data instances apart in kind alone; a kind variable in a result kind alone
module Main where
import GHC.TypeLits
import Data.Kind
data family D (a :: k) :: Type
data instance D (a :: Natural) = DN Int deriving Show
data instance D (a :: Symbol) = DS Bool deriving Show
newtype instance D Maybe = DM Char deriving Show
type T :: k -> Type
data T a = MkT deriving Show
data W :: k -> Type where { W :: Int -> W a }
class P (a :: k) where
  type Q a :: Type
instance P Int where type Q Int = Bool
instance P Maybe where type Q Maybe = Char
instance P 'True where type Q 'True = Int
main :: IO ()
main = do
  print (DN 1 :: D 3, DS True :: D "x", DM 'c', MkT :: T Maybe, MkT :: T 3)
  print (True :: Q Int, 'x' :: Q Maybe, 3 :: Q 'True, case (W 3 :: W Int) of W n -> n)
