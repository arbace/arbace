{-# LANGUAGE RebindableSyntax, OverloadedStrings #-}
-- haskell-words-1224: a string literal and its pattern stand for the fromString and (==) in scope
module Main where
import Prelude hiding (fromString, (==))
import qualified Prelude as P
newtype N = N Int
fromString :: String -> N
fromString s = N (length s)
(==) :: N -> N -> Bool
N a == N b = a P.== b
f :: N -> Int
f "abc" = 1
f "z" = 2
f _ = 3
main :: IO ()
main = print (f "xyz") >> print (f "q") >> print (f "qq")
