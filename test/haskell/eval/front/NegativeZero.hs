{-# LANGUAGE NegativeLiterals #-}
-- haskell-words-1224: -0.0 as one literal is negate of 0.0 (it was negated twice)
module Main where
main :: IO ()
main = do
  print (isNegativeZero (negate 0 :: Double)); print (negate 0 :: Double); print (-0.0 :: Double); print (1 / (-0.0) :: Double); let { z = 0 :: Double }; print (isNegativeZero (negate z)); print (isNegativeZero (-z)); print (isNegativeZero (-0.0))
