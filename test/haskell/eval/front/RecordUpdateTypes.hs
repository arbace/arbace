{-# LANGUAGE GADTs, RankNTypes #-}
data T a where A :: Show a => { v :: a, k :: Int } -> T a
g :: T Int -> T Bool
g x = x { v = True }
s :: T a -> String
s (A a n) = show a ++ show n
data R f a b = R { rf :: f a, rb :: b, rc :: Maybe b } | N { rf :: f a } deriving Show
data E a = forall x. Show x => E { ea :: a, ex :: x, en :: Int }
main = do
  putStrLn (s (g (A 1 2)))
  print ((R [1] 'c' Nothing) { rb = True, rc = Just False }, (N [1] :: R [] Int Char) { rf = Just "a" })
  case (E 'c' "x" 3) { ea = 3.5 } of E a b c -> print (a, show b, c)
  let r = (1, 2) in print r
