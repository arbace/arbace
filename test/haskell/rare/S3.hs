{-# LANGUAGE BlockArguments, LexicalNegation, OverloadedStrings, EmptyCase, StaticPointers, LambdaCase, MultiWayIf #-}
{-# LANGUAGE TemplateHaskell, QuasiQuotes, ImplicitParams, MultilineStrings, NumDecimals #-}
module S3 where

import Data.List (foldl')

-- layout's parse-error(t)
a1 = let x = 1 in x
a2 = (case 1 of y -> y)
a3 x = case x of
  Just y | y > 0 -> 1
         | otherwise -> 2
  Nothing -> 3
  where z = 4
a4 = do a; b
a5 c = if c then do x else y
a6 = do
  x <- foo
  let y = x
      z = y
  if x then bar else baz
  if x
    then bar
    else baz
  case x of
    1 -> return ()
    _ -> return ()
  foo
    `bar` baz
  return $ x + y
a7 = [x | Just x <- xs, let y = x, odd y]
a8 = (,) 1 2 `seq` (, 2) 1 `seq` (1, , 3) 2 4
a9 = (\x y -> x) 1 2
a10 = f x where { f = id; x = 1 }
a11 = case () of {}
a12 x = case x of {}
a13 = \x -> case x of { 1 -> 2 ; _ -> 3 }
a14 !x ~(y, z) w@(Just v) = x
a15 = -1 `max` (-2) - 3
a16 = (- x) . negate
a17 = foo do
  bar
a18 = when True \case
  _ -> 1
a19 = static id
a20 = let ?x = 1 in ?x
a21 = 'a1 `seq` ''Maybe `seq` 'Just
a22 [qq|raw|] = $x
a23 :: $(t) -> [ty|Int|]
a23 = undefined
a24 = 1e3 + 0.5e-2 + 0x10 + 1_0
a25 = r { f1 = 1, M.f2 = 2 } `seq` R { .. } `seq` r { f1 }
a26 x | Just y <- x, let z = y, z > 1 = z
      | otherwise = 0
a27 = foldl' (+) 0 [1, 2 .. 10] + sum [1 ..] + sum [1, 3 ..] + sum [1 .. 5]
a28 = [1] ++ [] ++ [ ] ++ ["s", "\1234\&5\SO\&H"]
infixr 5 +++
(+++) :: [a] -> [a] -> [a]
xs +++ ys = xs ++ ys
x `op` y = x
(f `op2` g) x = f x
a29 = let infixl 1 #; a # b = a in 1 # 2
a30 = x :: Int
a31 = _hole + _
a32 = (+) <$> Just 1 <*> Just 2
a33 = """
  multi
  """
a34 = do { x <- y
         ; z }
a35 = case x of
  y -> do
    z
  where w = 1
a36 = [e | e <- es] where es = []
a37 = if | otherwise -> 1
  where
a38 = id $ \x ->
  x
a39 = \ (Just x) _ -> x
a40 = (`elem` "ab") 'a'
