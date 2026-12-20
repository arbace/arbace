{-# LANGUAGE Arrows #-}
{-# LANGUAGE RequiredTypeArguments #-}
module CmdForall where

f = proc x -> (forall a. (_ -< _))
