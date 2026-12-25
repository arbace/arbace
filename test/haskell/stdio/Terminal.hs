{-# LANGUAGE CApiFFI #-}
import Foreign.C
import System.IO
foreign import ccall "puts" c_puts :: CString -> IO CInt
main :: IO ()
main = do
  mapM_ (\h -> hIsTerminalDevice h >>= print) [stdin, stdout, stderr]
  hGetBuffering stdout >>= print
  putStrLn "a line" >> hPutStrLn stderr "err 1"
  _ <- withCString "of C" c_puts
  hPutStrLn stderr "err 2"
  hGetEcho stdin >>= print
  hSetEcho stdin False
  hGetEcho stdin >>= print
  hSetBuffering stdin NoBuffering
  hGetBuffering stdin >>= print
  putStr "end\n"
