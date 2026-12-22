{-# LANGUAGE Arrows #-}
module CmdRecordDotDot where

f = proc x -> (_ -< _) { a = _ -< _, .. }
