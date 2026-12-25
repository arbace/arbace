{-# LANGUAGE RoleAnnotations, UnboxedTuples #-}
module Main where
import Data.Coerce
import Data.Proxy
import Foreign.Ptr
import {- the program's own -} Own.Roles
-- an imported type's roles: without its invisible kind arguments' (Proxy), and in an own interface as inferred or annotated
type role Mine phantom
newtype Mine a = Mine (Ptr' a) deriving Show
type role Tg phantom
data Tg a = Tg (Tag a) (Px a) deriving Show
act :: Act s Int -> Act s Age
act = coerce
co :: Co Int Int -> Co Age Int
co = coerce
k :: K Int Int -> K Bool Age
k = coerce
main :: IO ()
main = do
  print (coerce (Proxy :: Proxy Int) :: Proxy Bool, coerce (Proxy :: Proxy Maybe) :: Proxy [])
  print (coerce nullPtr == (nullPtr :: Ptr Age))
  print (coerce (Mine (Ptr' 3) :: Mine Int) :: Mine Bool, coerce (Tg Tag Px :: Tg Int) :: Tg Char)
  print (coerce (Tag :: Tag Int) :: Tag Char, coerce (Px :: Px Maybe) :: Px [])
  print (coerce (Pair 1 'x' :: Pair Int Char) :: Pair Age Char, coerce (Ptr' 1 :: Ptr' Int) :: Ptr' [Bool])
  print (size (coerce (hide [1 :: Int, 2]) :: Hide Age))
  print (run (act (Act (\s -> (# s, 3 #)))), case co Co of Co -> 1, k (K 4))
