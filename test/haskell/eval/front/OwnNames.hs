{-# LANGUAGE RecordWildCards, NamedFieldPuns, RoleAnnotations, StandaloneKindSignatures #-}
-- managed-left-1224: a module may declare a name an import brings too. Its definitions, signatures, fixities, pragmas and record
-- fields speak of its own (GHC.Rename.Env's lookupTopBndrRn, lookupSigOccRn, lookupRecFieldOcc); only a use must say which.
module Main where

import Data.Kind (Type)
import Data.List (sortBy)
import Prelude
import qualified Prelude as P

type Maybe :: Type -> Type
type role Maybe representational
data Maybe a = Nothing | Just { either :: a }

newtype Bool = True P.Int

class Eq a where
  (==) :: a -> a -> Int
  infix 4 ==
  _ == _ = 5
  {-# INLINE (==) #-}
  {-# MINIMAL #-}

instance Main.Eq P.Int where
  {-# INLINE (==) #-}
  (==) :: P.Int -> P.Int -> P.Int
  a == b = a P.+ b

instance Main.Eq Main.Bool

class Container f where
  filter :: (a -> P.Bool) -> f a -> f a
  null :: f a -> P.Bool
  null _ = False
  {-# MINIMAL filter #-}

newtype L a = L { unL :: [a] }

instance Container L where
  filter p (L xs) = L [x | x <- xs, p x]
  {-# INLINE filter #-}

lookup :: Int -> Int
lookup x = x + 1
{-# INLINE lookup #-}

(zip, unzip) = (3 :: Int, 4 :: Int)

sum, product :: Int -> Int -> Int
sum a b = a + b
a `product` b = a * b
infixr 7 `product`
infixr 6 `sum`

infixl 6 !!
(!!) :: Int -> Int -> Int
a !! b = a * b + zip'
  where { zip' = 1; map = 7 }

data R = R { words :: Int, count :: Int } deriving Show

bump :: R -> R
bump r = r { words = 5, count = 6 }

total, wild :: R -> Int
total R { words, count } = words + count
wild R {..} = words * count

main :: IO ()
main = do
  print (Main.lookup 1 + Main.zip + Main.unzip)
  print ((1 :: Int) Main.== 2, Main.True 1 Main.== Main.True 2)
  print (unL (Main.filter even (L [1, 2, 3, 4 :: Int])), Main.null (L "x"))
  print (2 `Main.product` 3 `Main.sum` (4 :: Int), 2 Main.!! 3 Main.!! 4)
  print (case Main.Just { Main.either = 'c' } of { Main.Just c -> c; Main.Nothing -> 'n' })
  print (bump (R { words = 1, count = 2 }), total (R 1 2), wild (R { count = 3, words = 4 }))
