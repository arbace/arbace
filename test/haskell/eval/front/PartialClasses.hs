{-# LANGUAGE PartialTypeSignatures, ScopedTypeVariables, FlexibleContexts, TypeFamilies, TypeOperators #-}
-- hsi-partial-sig-1230: a signature `(C a, _) => ...` states C a and its type; the wildcard is the constraints the binding needs besides
module Main (main) where
import Control.Monad.State
import qualified Data.Map as M

same :: (Show a, _) => a -> a -> String
same x y = if x == y then show x else "differ"

top :: (Ord a, _) => a -> a -> Bool
top x y = x > y || x == y

both :: (Show a, _) => a -> b -> String
both = \x y -> show x ++ show y

whole :: (Show a, _) => a -> _
whole x = show (x, x < x)

fixed :: (a ~ Int, _) => a -> b -> String
fixed x y = show (x + 1) ++ show y

group :: forall k v. (Ord k, _) => [(k, v)] -> M.Map k [String]
group = foldr ins M.empty where
  ins :: (k, v) -> M.Map k [String] -> M.Map k [String]
  ins (k, v) = M.insertWith (++) k [show v]

class Shape s where { area :: s -> Int; name :: s -> String; name _ = "shape" }
newtype Sq = Sq Int
instance Shape Sq where area (Sq n) = n * n

tick :: (MonadState Int m, _) => s -> m String
tick s = do
  n <- get
  put (n + area s)
  pure (name s ++ show n)

-- a group of two, the second without a signature
down :: (Show a, _) => Int -> a -> String
down 0 x = show x
down n x = if x == x then down (n - 1) x else up n x
up n x = down n x ++ show n

main :: IO ()
main = do
  putStrLn (same 'a' 'a' ++ same [1 :: Int] [2])
  print (top 'b' 'a', top (1 :: Int) 2)
  putStrLn (both 'x' True ++ both () "s")
  putStrLn (whole 'c' ++ whole [()])
  putStrLn (fixed 1 'c')
  print (group [(True, 'a'), (False, 'b'), (True, 'c')])
  print (runState (tick (Sq 3) >> tick (Sq 2)) (1 :: Int))
  putStrLn (down 3 'z' ++ up 0 True)
