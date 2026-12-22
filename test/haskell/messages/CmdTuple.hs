{-# LANGUAGE Arrows #-}
module CmdTuple where

f = proc x -> (_ -< _,
               _ -< _,
               _ -< _,
               _ -< _,
               _ -< _)
