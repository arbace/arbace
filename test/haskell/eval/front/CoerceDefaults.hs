import Data.Coerce
import Data.Ord (Down (..))
import Data.Monoid
sd :: Ord a => [a] -> [a]
sd xs = coerce (ins (coerce xs)) where { ins :: Ord b => [Down b] -> [Down b]; ins = foldr i []; i x [] = [x]; i x (y : r) = if x <= y then x : y : r else y : i x r }
sm :: Num a => [a] -> a
sm = getSum . foldMap coerce
data Pair a b = Pair a b deriving Show
main = do
  print (sd [1, 3, 2], sm [1, 2, 3 :: Int])
  print (coerce (Pair (Sum 1) 'c') :: Pair Int Char)
