{-# LANGUAGE NoTraditionalRecordSyntax, GADTs #-}
module RecGadt where

data T where
  T :: { a :: Int } -> T
