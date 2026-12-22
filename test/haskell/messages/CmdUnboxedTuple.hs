{-# LANGUAGE Arrows, UnboxedTuples #-}
module CmdUnboxedTuple where

f = proc x -> (# _ -< _, _ -< _ #)
