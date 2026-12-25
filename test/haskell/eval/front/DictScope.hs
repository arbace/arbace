{-# LANGUAGE ConstraintKinds, GADTs, TypeFamilies, UndecidableInstances, UndecidableSuperClasses, AllowAmbiguousTypes #-}
module Main where
import Data.Kind
-- a pattern's dictionary is its alternative's: the scrutinee and a sibling have their own
data Dict c where Dict :: c => Dict c
have :: forall c. c => Dict c
have = Dict
left :: Dict (a, b) -> Dict a
left Dict = Dict
swap :: Dict (a, b) -> Dict (b, a)
swap Dict = Dict
eqd :: Dict (a ~ b) -> a -> b
eqd Dict x = x
eqs :: Dict (a ~ b, Show b) -> a -> String
eqs Dict x = show x
type family All c xs :: Constraint where { All c () = (); All c (x, xs) = (c x, All c xs) }
all2 :: All Show (a, (b, ())) => a -> b -> String
all2 a b = show a ++ show b
instance Show (Int -> Int) where show _ = "<fun>"
two :: Maybe (Dict (Show Int)) -> Int -> String
two m n = case m of { Just Dict -> show n; Nothing -> 'n' : show n }
late :: Dict (Show a, Eq a) -> a -> IO ()
late d x = do { Dict <- pure d; print x; print (x == x) }
each :: [Dict (Show a)] -> a -> [String]
each ds x = [ show x | Dict <- ds ]
main :: IO ()
main = do
  case (have :: Dict (Show Bool)) of Dict -> print True
  case (have :: Dict (Eq Int, Show Int)) of Dict -> print (2 == (3 :: Int))
  case swap (Dict :: Dict (Show Int, Eq Bool)) of { Dict -> case left (Dict :: Dict (Show Bool, ())) of Dict -> print (True == True) }
  print (eqd Dict True, eqs Dict 'c') >> putStrLn (all2 True 'c')
  Dict <- pure (have :: Dict (Show (Int -> Int)))
  print ((+ 1) :: Int -> Int)
  putStrLn (two (Just Dict) 1 ++ two Nothing 2)
  late Dict 'l' >> print (each [Dict, Dict] 'e')
