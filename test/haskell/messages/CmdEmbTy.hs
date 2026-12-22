{-# LANGUAGE Arrows, ExplicitNamespaces, RequiredTypeArguments #-}
module CmdEmbTy where

f = proc x -> type (Maybe Int)
