package filelock;

import java.io.BufferedReader;
import java.io.File;
import java.io.IOException;
import java.io.InputStreamReader;
import java.io.RandomAccessFile;
import java.nio.channels.FileChannel;
import java.nio.channels.FileLock;
import java.nio.channels.OverlappingFileLockException;
import java.nio.file.StandardOpenOption;
import java.util.ArrayList;
import java.util.List;

/**
 * File locks between channels and between processes, and the process's own identity (A24 and A25 of the Ghidra
 * demo's G3 plan: Ghidra's LockFile and its .sla.lock files, the Application's log naming its process). The
 * parent holds locks on a file; it runs itself (ProcessHandle.current().info().command()) as the other process
 * (arguments "child MODE FILE") and prints what that one says.
 */
public class Main {

    /** The other process's answer to a request on the file: "null" (tryLock: held elsewhere), "lock" or a wait's end. */
    static List<String> child(String mode, File file) throws Exception {
        String cmd = ProcessHandle.current().info().command().get();
        Process p = new ProcessBuilder(cmd, "child", mode, file.getPath()).redirectError(ProcessBuilder.Redirect.INHERIT).start();
        List<String> out = new ArrayList<>();
        BufferedReader r = new BufferedReader(new InputStreamReader(p.getInputStream(), "UTF-8"));
        for (String line = r.readLine(); line != null; line = r.readLine())
            out.add(line);
        p.waitFor();
        return out;
    }

    static void say(String what, List<String> lines) {
        System.out.println(what + ": " + lines);
    }

    static void parent(String dir) throws Exception {
        // A25: the process's identity, as the kernel names it
        long pid = ProcessHandle.current().pid();
        long proc = Long.parseLong(new File("/proc/self").getCanonicalFile().getName());
        System.out.println("pid: " + (pid > 0) + " " + (pid == proc) + " " + (ProcessHandle.current().isAlive()));

        new File(dir).mkdirs();
        File file = new File(dir, "g3-filelock.sla.lock");
        file.delete();
        RandomAccessFile raf = new RandomAccessFile(file, "rw");
        FileChannel ch = raf.getChannel();

        // the first lock of the file: exclusive, the whole file
        FileLock l = ch.tryLock();
        System.out.println("tryLock: " + (l != null) + " valid " + l.isValid() + " shared " + l.isShared()
                           + " size " + (l.size() == Long.MAX_VALUE) + " channel " + (l.channel() == ch));
        // a second channel of this process: the process's table refuses it
        FileChannel ch2 = FileChannel.open(file.toPath(), StandardOpenOption.READ, StandardOpenOption.WRITE);
        try {
            ch2.tryLock();
            System.out.println("second channel: locked");
        } catch (OverlappingFileLockException e) {
            System.out.println("second channel: OverlappingFileLockException");
        }
        // another process: refused (tryLock gives null), shared or not
        say("other process, exclusive", child("try", file));
        say("other process, shared", child("shared", file));
        // released: the file is free
        l.release();
        System.out.println("released: valid " + l.isValid());
        say("other process after release", child("try", file));

        // a shared lock of a range: another process may share it, not take it exclusively
        FileLock s = ch.tryLock(0, 10, true);
        System.out.println("shared lock: " + (s != null) + " " + s.isShared() + " " + s.position() + " " + s.size());
        say("other process shares it", child("shared", file));
        say("other process wants it exclusively", child("try", file));
        s.close();
        System.out.println("closed lock: valid " + s.isValid());

        // lock() waits for the other process's lock: the child holds it for a moment
        FileLock t = ch.lock();
        Process p = new ProcessBuilder(ProcessHandle.current().info().command().get(), "child", "wait", file.getPath())
            .redirectError(ProcessBuilder.Redirect.INHERIT).start();
        Thread.sleep(500);
        System.out.println("child waits for the lock: " + p.isAlive());
        t.release();
        BufferedReader r = new BufferedReader(new InputStreamReader(p.getInputStream(), "UTF-8"));
        List<String> out = new ArrayList<>();
        for (String line = r.readLine(); line != null; line = r.readLine())
            out.add(line);
        p.waitFor();
        say("child after the release", out);

        // closing the channel releases its lock
        FileLock u = ch.tryLock();
        System.out.println("locked again: " + (u != null));
        ch.close();
        System.out.println("closed channel: valid " + u.isValid());
        say("other process after the close", child("try", file));
        ch2.close();
        raf.close();
        file.delete();
    }

    static void child(String mode, String path) throws Exception {
        RandomAccessFile raf = new RandomAccessFile(path, "rw");
        FileChannel ch = raf.getChannel();
        if (mode.equals("try")) {
            FileLock l = ch.tryLock();
            System.out.println(l == null ? "null" : "lock");
        } else if (mode.equals("shared")) {
            FileLock l = ch.tryLock(0, 10, true);
            System.out.println(l == null ? "null" : "lock");
        } else {
            FileLock l = ch.lock();
            System.out.println("lock after waiting " + l.isValid());
        }
        raf.close();
    }

    public static void main(String[] args) throws Exception {
        if (args.length > 0 && args[0].equals("child"))
            child(args[1], args[2]);
        else
            parent(args.length > 0 ? args[0] : ".tmp/tmp");
    }
}
