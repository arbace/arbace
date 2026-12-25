{-# LANGUAGE EmptyCase #-}
import Data.Foldable
data V a deriving (Show, Read, Eq, Ord, Functor, Foldable, Traversable)
f :: V Int -> Int
f x = case x of {}
main = do
  print ([] :: [V Int], map (fmap (+ 1)) ([] :: [V Int]))
  print (length (undefined :: V Int), reads "x" :: [(V Int, String)])
