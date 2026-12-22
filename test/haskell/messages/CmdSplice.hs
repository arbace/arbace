{-# LANGUAGE Arrows, TemplateHaskell #-}
module CmdSplice where

f = proc x -> $(foo)
