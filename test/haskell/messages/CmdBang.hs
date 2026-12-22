{-# LANGUAGE Arrows #-}
module CmdBang where

f = proc x -> (! (_ -< _))
