{-# LANGUAGE Arrows #-}
module CmdRecord where

f = proc x ->
      (_ -< _) { a = _ -< _,
                 b = _ -< _,
                 c = _ -< _ }
