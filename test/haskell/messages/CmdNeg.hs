{-# LANGUAGE Arrows #-}
module CmdNeg where

f = proc x -> - (_ -< _)
