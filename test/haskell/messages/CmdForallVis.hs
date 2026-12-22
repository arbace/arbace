{-# LANGUAGE Arrows #-}
{-# LANGUAGE RequiredTypeArguments #-}
module CmdForallVis where

f = proc x -> (forall a -> (_ -< _))
