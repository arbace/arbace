{-# LANGUAGE Arrows #-}
module CmdAs where

f = proc x -> x@(_ -< _)
