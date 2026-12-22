{-# LANGUAGE Arrows, TypeApplications #-}
module CmdAppType where

f = proc x -> (_ -< _) @(Maybe Int)
