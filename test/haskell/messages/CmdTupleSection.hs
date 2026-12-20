{-# LANGUAGE Arrows #-}
module CmdTupleSection where

f = proc x -> (_ -< _, , _ -< _)
