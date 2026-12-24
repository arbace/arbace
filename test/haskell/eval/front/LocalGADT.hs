{-# LANGUAGE GADTs #-}
-- haskell-locals-1224: a local binding without a signature in a signed one, its type fixed by the outside: the equalities of
-- a GADT match inside it wait for that (MonoLocalBinds); each of these was refused, "cannot unify Bool with Int"
module Main where

data E a where
  I :: Int -> E Int
  B :: Bool -> E Bool

data R a where
  RI :: Show x => x -> R Int
  RB :: R Bool

inLet :: E a -> a
inLet e = let go = case e of
                I n -> n
                B b -> b
          in go

inWhere :: E a -> a
inWhere e = go
  where go = case e of
          I n -> n
          B b -> b

several :: E a -> a
several e = let k = 1
                go = case e of { I n -> n + k - 1; B b -> b }
                h = go
            in h

underLambda :: E a -> a
underLambda e = let go = \_ -> case e of { I n -> n; B b -> b } in go ()

asArgument :: E a -> a
asArgument e = let go = id (case e of { I n -> n; B b -> b })
                   gp = id $ case e of { I n | n > 0 -> n | otherwise -> 0; B b -> if b then b else not b }
               in if True then go else gp

lists :: E a -> [a]
lists e = let go = case e of { I n -> [n]; B b -> [b, not b] }
              twice = go ++ go
          in twice

compared :: Eq a => E a -> a -> Bool
compared e x = let eq = case e of { I n -> n == x; B b -> b == x } in eq

dictionary :: R a -> a -> String
dictionary r a = let go = case r of { RI x -> show x ++ show (a + 1); RB -> show a } in go

applied :: E a -> a
applied e = id (case e of { I n -> n; B b -> b })

nested :: E a -> E b -> (Int, b)
nested x y = case x of
  I n -> let v = case y of { I m -> m; B b -> b } in (n, v)
  B _ -> let v = case y of { I m -> m; B b -> b } in (0, v)

-- the branches' own types (the literals') are not those of the binding
branchLocal :: E a -> a -> [a]
branchLocal e x = let ys = case e of { I n -> [n, 2]; B b -> [b] }
                      zs = x : ys
                  in zs

main :: IO ()
main = do
  print (inLet (I 1), inLet (B True))
  print (inWhere (I 2), inWhere (B False))
  print (several (I 3), several (B True))
  print (underLambda (I 4), asArgument (I 5), asArgument (B True))
  print (lists (I 6), lists (B True))
  print (compared (I 7) 7, compared (B True) False, applied (I 8))
  putStrLn (dictionary (RI True) 1 ++ " " ++ dictionary RB False)
  print (nested (I 9) (B True), nested (B True) (I 10), branchLocal (I 1) 7, branchLocal (B True) False)
