{-# LANGUAGE Arrows #-}
module CmdBangPrefix where

f = proc x -> !(_ -< _)
