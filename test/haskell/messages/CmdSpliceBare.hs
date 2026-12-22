{-# LANGUAGE Arrows, TemplateHaskell #-}
module CmdSpliceBare where

f = proc x -> $foo
