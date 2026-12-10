{-# LANGUAGE Arrows, LambdaCase, QuasiQuotes, TransformListComp #-}
module S4 where

import Control.Arrow

a1 = proc (x, y) -> f -< x + y
a2 = proc x -> x >- f
a3 = proc x -> g x >>- f
a4 f = proc x -> do
  let y = x + 1
  z <- (| (<+>) (f -< y) (returnA -< x) |)
  w <- (f -< x) <+> (returnA -< y) <+> (returnA -< z)
  v <- (\a -> f -< a) x
  u <- (\case { 0 -> f -< 1; n -> returnA -< n }) x
  let q = 2 in returnA -< q
  if x > 0
    then f -< x
    else returnA -< y
  (f -< x) `seq'` (returnA -< y)
  returnA -< (y, z, w, v, u)
a5 = proc x -> (| untilA (returnA -< x) (returnA -< x > 0) |)
a6 = proc x -> case x of
  Left l -> f -< l
  Right r | r > 0 -> returnA -< r
          | otherwise -> f -< r
a7 = proc x -> do { rec { y <- f -< (x, y) }; returnA -< y }
a8 = [x | x <- xs, then sortWith by x, then reverse]
a9 = [x | x <- xs, then group using inits]
f :: [qq|T|] -> [qq|U
  V|]
f [qq|p|] = [qq| e |]
