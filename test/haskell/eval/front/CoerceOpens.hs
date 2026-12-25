module Main where
import Data.Coerce
import Data.Functor.Identity (Identity (..))
import Data.Monoid
-- a coercion whose other side nothing says is defaulted: the newtypes whose constructors are in scope opened first
newtype Age = Age Int deriving Show
newtype N a = N a deriving Show
newtype W f = W (f Age)
g :: Age -> String
g a = let b = coerce a in show b
main :: IO ()
main = do
  print (coerce (Sum 3) + 1)
  putStrLn (concatMap (show . coerce) [Age 1, Age 2])
  print (coerce (N [Age 1])) >> print (coerce (W (Just (Age 1)))) >> print (coerce (Identity True))
  print (coerce (Just (Age 3))) >> print (coerce (Age 1, Sum 2.5))
  print (sum (map coerce [Age 1, Age 2]) + 1, foldr (\x acc -> coerce x + acc) 0 [Age 4, Age 5])
  putStrLn (g (Age 12))
