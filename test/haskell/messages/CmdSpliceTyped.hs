{-# LANGUAGE Arrows, TemplateHaskell #-}
module CmdSpliceTyped where

f = proc x -> $$(foo)
