{-# LANGUAGE Arrows, TemplateHaskellQuotes #-}
module CmdExprBracket where

f = proc x -> [|x|]
