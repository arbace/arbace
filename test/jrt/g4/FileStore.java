// A34 of the Ghidra case study's G4 plan (doc/go/JRT-NOTES.md, "As built: G4's A34"): a program's own file store, as
// Ghidra's db package keeps its buffer files (LocalBufferFile: RandomAccessFile "rw" and "r", seek, write, read,
// readFully, setLength, a header read back, renameTo over an existing name, temp files) and LocalFileSystem's index and
// property files: RandomAccessFile and its FileChannel (positional read and write, size, truncate, force, position),
// Channels.newOutputStream over FileChannel.open, File.renameTo and Files.move over an existing name, deleteOnExit and
// the temp files' names; a truncated file refused as the JDK refuses it. Prints "ok" and exits 0 when every check holds.
package jrtg4;

import java.io.*;
import java.nio.ByteBuffer;
import java.nio.channels.*;
import java.nio.file.*;
import java.util.*;

public class FileStore {
    static int fails;

    static void check(boolean ok, String what) {
        if (!ok) {
            fails++;
            System.out.println("FAIL: " + what);
        }
    }

    interface Body {
        void run() throws Exception;
    }

    static String thrown(Body b) {
        try {
            b.run();
            return "none";
        } catch (Throwable t) {
            return t.getClass().getName() + ": " + t.getMessage();
        }
    }

    public static void main(String[] args) throws Exception {
        Path dir = Files.createTempDirectory("filestore");
        File f = new File(dir.toFile(), "buffers.gbf");
        int blockSize = 1024;

        // a buffer file as LocalBufferFile writes one: a header, then blocks at block-size offsets
        try (RandomAccessFile raf = new RandomAccessFile(f, "rw")) {
            check(raf.length() == 0 && raf.getFilePointer() == 0, "a new file is empty");
            raf.writeLong(0x2f30312c34292c2aL); // the magic
            raf.writeInt(blockSize);
            raf.writeInt(3);
            byte[] name = "database".getBytes("UTF-8");
            raf.writeInt(name.length);
            raf.write(name);
            check(raf.getFilePointer() == 8 + 4 + 4 + 4 + name.length, "pointer after the header " + raf.getFilePointer());
            for (int i = 0; i < 3; i++) {
                byte[] block = new byte[blockSize];
                Arrays.fill(block, (byte) ('a' + i));
                raf.seek(blockSize * (i + 1));
                raf.write(block, 0, blockSize);
            }
            check(raf.length() == blockSize * 4, "length after three blocks " + raf.length());
            raf.setLength(blockSize * 5); // grows (LocalBufferFile.setLength)
            check(raf.length() == blockSize * 5, "grown " + raf.length());
            raf.seek(blockSize * 5 + 10); // past the end: no change until a write
            check(raf.length() == blockSize * 5, "seek past the end keeps the length");
            raf.setLength(blockSize * 4 + 100); // shrinks
            check(raf.length() == blockSize * 4 + 100, "shrunk " + raf.length());
            check(raf.getFilePointer() == blockSize * 4 + 100, "the pointer past the new end moves to it: " + raf.getFilePointer());
        }
        // read back
        try (RandomAccessFile raf = new RandomAccessFile(f, "r")) {
            check(raf.readLong() == 0x2f30312c34292c2aL, "magic");
            check(raf.readInt() == blockSize && raf.readInt() == 3, "header ints");
            byte[] nm = new byte[raf.readInt()];
            raf.readFully(nm);
            check(new String(nm, "UTF-8").equals("database"), "name");
            raf.seek(blockSize * 2);
            byte[] b = new byte[blockSize];
            raf.readFully(b);
            check(b[0] == 'b' && b[blockSize - 1] == 'b', "block 2");
            raf.seek(blockSize * 4 + 90);
            byte[] tail = new byte[50];
            check(raf.read(tail) == 10, "a short read at the end");
            check(raf.read(tail) == -1, "end of file");
            check(thrown(() -> { raf.seek(0); raf.readFully(new byte[blockSize * 5]); }).startsWith("java.io.EOFException"),
                    "readFully past the end: EOFException");
            check(thrown(() -> raf.write(1)).equals("java.io.IOException: Bad file descriptor"),
                    "write on a read-only file: " + thrown(() -> raf.write(1)));
            check(thrown(() -> raf.setLength(0)).equals("java.io.IOException: Invalid argument"), // ftruncate on a read-only descriptor: EINVAL
                    "setLength on a read-only file: " + thrown(() -> raf.setLength(0)));
        }
        check(thrown(() -> new RandomAccessFile(new File(dir.toFile(), "absent"), "r")).startsWith("java.io.FileNotFoundException: ")
                && thrown(() -> new RandomAccessFile(new File(dir.toFile(), "absent"), "r")).endsWith("(No such file or directory)"),
                "an absent file: " + thrown(() -> new RandomAccessFile(new File(dir.toFile(), "absent"), "r")));
        check(thrown(() -> new RandomAccessFile(dir.toFile(), "rw")).endsWith("(Is a directory)"), "a directory");
        check(thrown(() -> new RandomAccessFile(f, "x")).startsWith("java.lang.IllegalArgumentException: Illegal mode \"x\""),
                "an illegal mode: " + thrown(() -> new RandomAccessFile(f, "x")));

        // the channel of a RandomAccessFile: positional reads and writes, size, truncate, force
        try (RandomAccessFile raf = new RandomAccessFile(new File(dir.toFile(), "chan.bin"), "rw");
                FileChannel ch = raf.getChannel()) {
            check(ch.size() == 0 && ch.position() == 0, "empty channel");
            ByteBuffer w = ByteBuffer.wrap("0123456789".getBytes("US-ASCII"));
            check(ch.write(w, 100) == 10, "positional write past the end");
            check(ch.size() == 110 && ch.position() == 0, "size after a positional write; the position is untouched: " + ch.position());
            ByteBuffer r = ByteBuffer.allocate(4);
            check(ch.read(r, 103) == 4 && new String(r.array(), "US-ASCII").equals("3456"), "positional read");
            check(ch.read(ByteBuffer.allocate(4), 110) == -1, "positional read at the end");
            check(ch.read(ByteBuffer.allocate(4), 5) == 4, "positional read in the hole");
            // the channel's position is the file's
            raf.seek(20);
            check(ch.position() == 20, "channel position follows the file: " + ch.position());
            ch.position(105);
            check(raf.getFilePointer() == 105, "file pointer follows the channel: " + raf.getFilePointer());
            ByteBuffer rest = ByteBuffer.allocate(20);
            check(ch.read(rest) == 5 && ch.position() == 110, "relative read to the end");
            check(ch.write(ByteBuffer.wrap(new byte[] {1, 2, 3})) == 3 && ch.size() == 113, "relative write appends");
            ch.truncate(50);
            check(ch.size() == 50 && ch.position() == 50, "truncate moves the position to the new size: " + ch.position());
            ch.truncate(80); // larger: no change
            check(ch.size() == 50, "truncate to a larger size leaves it");
            ch.force(true);
            ch.force(false);
            check(raf.length() == 50, "the file's length after the channel's truncate");
            ByteBuffer[] gather = {ByteBuffer.wrap(new byte[] {9, 9}), ByteBuffer.wrap(new byte[] {8})};
            ch.position(0);
            check(ch.write(gather) == 3, "gathering write");
            ch.transferTo(0, 3, Channels.newChannel(new ByteArrayOutputStream()));
            check(ch.isOpen(), "open");
        }

        // FileChannel.open with Channels.newOutputStream (FileUtilities.copyFile's writer)
        Path out = dir.resolve("copy.bin");
        try (OutputStream os = Channels.newOutputStream(FileChannel.open(out, StandardOpenOption.CREATE,
                StandardOpenOption.TRUNCATE_EXISTING, StandardOpenOption.WRITE))) {
            os.write(new byte[] {1, 2, 3, 4, 5});
        }
        check(Files.size(out) == 5, "FileChannel.open's stream wrote 5 bytes");
        try (FileChannel ch = FileChannel.open(out, StandardOpenOption.READ)) {
            check(ch.size() == 5, "FileChannel.open READ size");
            check(thrown(() -> ch.write(ByteBuffer.wrap(new byte[1]))).startsWith("java.nio.channels.NonWritableChannelException"),
                    "write on a read channel: " + thrown(() -> ch.write(ByteBuffer.wrap(new byte[1]))));
        }
        check(thrown(() -> FileChannel.open(dir.resolve("absent2"), StandardOpenOption.READ)).startsWith("java.nio.file.NoSuchFileException"),
                "FileChannel.open of an absent file");
        // a channel closed with its RandomAccessFile
        RandomAccessFile closed = new RandomAccessFile(new File(dir.toFile(), "c2"), "rw");
        FileChannel cc = closed.getChannel();
        closed.close();
        check(!cc.isOpen(), "closing the file closes its channel");
        check(thrown(() -> cc.size()).startsWith("java.nio.channels.ClosedChannelException"), "a closed channel: " + thrown(() -> cc.size()));

        // renames over an existing name (LocalBufferFile.renameTo, the index files' replacement)
        File a = new File(dir.toFile(), "a.tmp");
        File b = new File(dir.toFile(), "b.dat");
        Files.write(a.toPath(), "new".getBytes("UTF-8"));
        Files.write(b.toPath(), "old old".getBytes("UTF-8"));
        check(a.renameTo(b), "File.renameTo over an existing file");
        check(!a.exists() && new String(Files.readAllBytes(b.toPath()), "UTF-8").equals("new"), "the rename's result");
        check(!a.renameTo(new File(dir.toFile(), "x/y")), "renameTo into an absent directory is false");
        Files.write(a.toPath(), "newer".getBytes("UTF-8"));
        Files.move(a.toPath(), b.toPath(), StandardCopyOption.REPLACE_EXISTING);
        check(new String(Files.readAllBytes(b.toPath()), "UTF-8").equals("newer"), "Files.move REPLACE_EXISTING");
        Files.write(a.toPath(), "x".getBytes("UTF-8"));
        check(thrown(() -> Files.move(a.toPath(), b.toPath())).startsWith("java.nio.file.FileAlreadyExistsException"),
                "Files.move without REPLACE_EXISTING: " + thrown(() -> Files.move(a.toPath(), b.toPath())));
        // an open file renamed stays readable through the descriptor
        try (RandomAccessFile raf = new RandomAccessFile(b, "rw")) {
            File moved = new File(dir.toFile(), "moved.dat");
            check(b.renameTo(moved), "rename of an open file");
            raf.seek(0);
            byte[] d = new byte[5];
            raf.readFully(d);
            check(new String(d, "UTF-8").equals("newer"), "an open file renamed is read through its descriptor");
        }

        // temp files: the prefix, digits, the suffix (default ".tmp"), created empty, in the directory given
        File t1 = File.createTempFile("ghidra", ".gbf", dir.toFile());
        File t2 = File.createTempFile("ghidra", null, dir.toFile());
        check(t1.exists() && t1.length() == 0 && t1.getName().startsWith("ghidra") && t1.getName().endsWith(".gbf")
                && t1.getParentFile().equals(dir.toFile()), "temp file " + t1.getName());
        check(t2.getName().endsWith(".tmp") && !t1.equals(t2), "temp file default suffix " + t2.getName());
        check(thrown(() -> File.createTempFile("ab", ".x")).equals("java.lang.IllegalArgumentException: Prefix string \"ab\" too short: length must be at least 3"),
                "a short prefix: " + thrown(() -> File.createTempFile("ab", ".x")));
        Path t3 = Files.createTempFile(dir, "nio", ".bin");
        check(Files.exists(t3) && t3.getFileName().toString().startsWith("nio"), "Files.createTempFile");
        // deleteOnExit: recorded now, the file removed when the process ends (checked by the caller's directory listing)
        File doomed = new File(dir.toFile(), "doomed.tmp");
        Files.write(doomed.toPath(), new byte[1]);
        doomed.deleteOnExit();
        check(doomed.exists(), "still there before the exit");
        if (System.getProperty("jrt.print.doomed") != null) System.out.println("doomed " + doomed.getPath()); // for test/jrt/g4/check
        // File.delete of a non-empty directory is false, listing, length and lastModified
        File sub = new File(dir.toFile(), "sub");
        check(sub.mkdir() && !sub.mkdir() && new File(sub, "k").createNewFile() && !new File(sub, "k").createNewFile(), "mkdir, createNewFile");
        check(!sub.delete() && new File(sub, "k").delete() && sub.delete(), "delete of a non-empty directory");
        check(b.length() == 0 || new File(dir.toFile(), "moved.dat").length() == 5, "length of a file");
        check(new File(dir.toFile(), "moved.dat").lastModified() > 0, "lastModified");

        // a truncated file refused: a header shorter than its fields (the JDK's EOFException)
        File trunc = new File(dir.toFile(), "trunc.gbf");
        try (RandomAccessFile raf = new RandomAccessFile(trunc, "rw")) {
            raf.writeLong(0x2f30312c34292c2aL);
            raf.writeInt(blockSize); // the block count is missing
        }
        check(thrown(() -> {
            try (RandomAccessFile raf = new RandomAccessFile(trunc, "r")) {
                raf.readLong();
                raf.readInt();
                raf.readInt();
            }
        }).equals("java.io.EOFException: null"), "a truncated header: " + thrown(() -> {
            try (RandomAccessFile raf = new RandomAccessFile(trunc, "r")) {
                raf.readLong();
                raf.readInt();
                raf.readInt();
            }
        }));

        // FileInputStream / FileOutputStream beside (the packed database's copies), append mode
        File ap = new File(dir.toFile(), "ap.txt");
        try (FileOutputStream o = new FileOutputStream(ap)) {
            o.write("ab".getBytes("UTF-8"));
        }
        try (FileOutputStream o = new FileOutputStream(ap, true)) {
            o.write("cd".getBytes("UTF-8"));
        }
        try (FileInputStream in = new FileInputStream(ap)) {
            check(new String(in.readAllBytes(), "UTF-8").equals("abcd") && ap.length() == 4, "append");
        }
        try (FileInputStream in = new FileInputStream(ap); FileChannel ch = in.getChannel()) {
            check(ch.size() == 4 && ch.read(ByteBuffer.allocate(2), 1) == 2, "FileInputStream's channel");
        }
        System.out.println(fails == 0 ? "ok" : "FAILED " + fails);
        System.exit(fails == 0 ? 0 : 1);
    }
}
