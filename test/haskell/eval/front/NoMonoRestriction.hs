{-# LANGUAGE NoMonomorphismRestriction #-}
-- haskell-words-1224: a binding without arguments or signature is general; a local one is evaluated at each use
module Main where
import Data.List
import System.IO.Unsafe

said :: String -> a -> a
said s x = unsafePerformIO (putStrLn s >> return x)

plus = (+)
sum2 = foldl' (+) 0
sh = show

main :: IO ()
main = do
  print (plus 1 2)
  print (plus 1.5 2)
  let n = said "eval" (3 + 4)
  print (n + n)
  print (n + 0.5)
  print (sum2 [1, 2 :: Int])
  print (sum2 [1.5, 2 :: Double])
  putStrLn (sh 1 ++ sh True)
