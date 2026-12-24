{-# LANGUAGE Strict #-}
-- haskell-words-1224: Strict implies StrictData: a constructor's fields are strict, a ~ one and NoStrictData's not
module Main where
import Control.Exception
data T = T Int ~Int
data U = U { ua :: Int }
main :: IO ()
main = do
  ~r <- try (evaluate (T (error "a") 1)) :: IO (Either ErrorCall T)
  putStrLn (either (const "strict") (const "lazy") r)
  ~r <- try (evaluate (U (error "a"))) :: IO (Either ErrorCall U)
  putStrLn (either (const "strict") (const "lazy") r)
  ~r <- try (evaluate (T 1 (error "b"))) :: IO (Either ErrorCall T)
  putStrLn (either (const "strict") (const "lazy") r)
