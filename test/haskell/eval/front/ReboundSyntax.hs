{-# LANGUAGE RebindableSyntax, NPlusKPatterns, NegativeLiterals #-}
-- haskell-words-1224: a literal, its pattern, n+k, a minus and an if stand for the names in scope
module Main where
import Prelude hiding (fromInteger, (==), (>=), (-), negate)
import qualified Prelude as P
one, zero, ten :: Int
one = length "x"
zero = length ""
ten = length "0123456789"
fromInteger :: Integer -> Int
fromInteger n = P.fromInteger n P.+ one
(==), (>=) :: Int -> Int -> Bool
a == b = (a P.- b) P.== one
a >= b = a P.>= b
(-) :: Int -> Int -> Int
a - b = a P.- b P.* ten
negate :: Double -> Double
negate x = x P.+ 0.25
f :: Int -> String
f 3 = "three"
f _ = "other"
g :: Int -> Int
g (n+2) = n
g _ = 0
h :: Int -> Int
h x = let fromInteger _ = x in 7
ifThenElse :: Bool -> a -> a -> a
ifThenElse c a b = case c of { True -> b; False -> a }
r :: Rational -> Double
r x = let fromRational y = P.fromRational y P.* P.fromRational y in 1.5
main :: IO ()
main = putStrLn (f 3) P.>> putStrLn (f 4) P.>> print (g 50) P.>> print (h 11) P.>> print (- 1.5) P.>> print (-0.0 :: Double) P.>> putStrLn (if True then "then" else "else") P.>> print (r 2.5)
