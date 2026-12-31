{-# LANGUAGE GHC2021, PartialTypeSignatures #-}
-- hsi-partial-sig-1230: functions that call each other, each with a partial signature of variables of its own: inferred together,
-- the variables of two signatures may be one (GHC's Note [Type variables in partial type signatures]), and a pattern's variable
-- with a whole signature beside them. The expected output is GHC 9.14.1's
module Main (main) where

import Data.Int

ev :: _ => a -> Bool
ev k = if k == 0 then True else od (k - 1)

od :: _ => b -> Bool
od k = if k == 0 then False else ev (k - 1)

ping :: (Show s, _) => t -> s -> [String]
ping n v = if n <= 0 then [show v] else show n : pong v (n - 1)

pong :: _ => p -> q -> [String]
pong v n = if n <= 0 then [] else show v : ping (n - 1) v

main :: IO ()
main = do
  print (ev (4 :: Int), od (4 :: Integer))
  print (ping (3 :: Int) 'c', pong True (2.5 :: Double))
  print (ping @Char @Int8 2 (toEnum 99))
