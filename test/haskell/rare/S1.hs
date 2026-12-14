{-# LANGUAGE Arrows, TemplateHaskell, RecursiveDo, TransformListComp, MultiWayIf, LambdaCase #-}
{-# LANGUAGE OverloadedRecordDot, RecordWildCards, NamedFieldPuns, ViewPatterns, PatternSynonyms #-}
{-# LANGUAGE ImplicitParams, OverloadedLabels, UnboxedSums, UnboxedTuples, MagicHash, ParallelListComp, ExplicitNamespaces #-}
-- | A module of rare syntax
module S1 (module S1, pattern P, type (+), T(.., C1)) where

import qualified Data.List as L hiding (sort)
import Control.Arrow ((>>>), Arrow(..))
import {-# SOURCE #-} safe qualified Foo.Bar as B (x, type T, pattern Q)
import Data.Map qualified as M

{-# DEPRECATED f "Use 'g' instead, or L.sort" #-}
{-# WARNING in "x-partial" h ["not 'total'", "see 'L.head'"] #-}
f, h :: Int -> Int
f = id
h = id

pattern P :: Int -> Maybe Int
pattern P x <- Just x where
  P x = Just (x + 1)

pattern Q{qa, qb} = (qa, qb)

data T = C1 { fa :: !Int, fb :: {-# UNPACK #-} !Double } | C2 Int `Op` Bool

addA f g = proc x -> do
  y <- f -< x
  z <- g -<< x + 1
  rec w <- f -< z
  (| untilA (returnA -< y) |)
  if y > 0 then returnA -< y else returnA -< z
  case y of { 0 -> returnA -< 1; _ -> returnA -< w }
  returnA -< y + z

thq = [| \x -> $(varE 'x) + $$(liftTyped 1) |]
thd = [d| data X = X deriving Show |]
tht = [t| Maybe $(conT ''Int) |]
thp = [p| (Just y) |]
tte = [|| 1 + 2 ||]
splice = $(return [])

m = mdo { xs <- return (1:xs); return () }
lc = [ (x, y) | x <- [1..10], then take 5, y <- "ab", then group by x using groupWith ]
pc = [ x + y | x <- xs | y <- ys ]
mwi x = if | x > 0 -> 1 | otherwise -> 0
lam = \case { Just x -> x; Nothing -> 0 }
lams = \cases { x (Just y) -> x + y; _ _ -> 0 }
rd r = r.field.sub + (.field) r
rw C1{..} = fa
np C1{fa, fb = b} = fa
vp (length -> n) = n
ip = ?x + 1
lbl = #name
us = (# 1 | #)
ut (# a, b #) = a
neg = (- 1) `seq` (subtract 1) `seq` negate (-x)
sect = (`div` 2) . (2 `div`) . (+ 1) . (1 +)
tyapp = show @Int 3
