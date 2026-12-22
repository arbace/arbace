{-# LANGUAGE Arrows #-}
{-# LANGUAGE LinearTypes #-}
{-# LANGUAGE RequiredTypeArguments #-}
module CmdMult where

f = proc x -> ((_ -< _) %(_ -< _) -> (_ -< _))
