package demo.edt;

import java.awt.EventQueue;
import java.awt.GraphicsEnvironment;
import java.awt.event.ActionEvent;
import java.awt.event.ActionListener;
import java.util.ArrayList;
import java.util.EventListener;
import java.util.List;
import java.util.concurrent.CountDownLatch;
import java.util.concurrent.TimeUnit;
import javax.swing.SwingUtilities;
import javax.swing.Timer;

// A32's sample of the event dispatch thread, headless: a javax.swing.Timer that fires, SwingUtilities.invokeAndWait and
// invokeLater, as the Ghidra demo's G2 tests use them (ExpiringSwingTimerTest, ThreadedXmlParserTest). Every line it prints
// is deterministic: the timer's events are counted, and the threads are named by whether they are the dispatch thread.
public class Main {
    // A listener of a class of the program's own, as Ghidra's GhidraSwingTimer is.
    static final class Ticks implements ActionListener {
        final List<String> seen = new ArrayList<>();
        final CountDownLatch done;
        final int stopAt;
        Ticks(int stopAt) {
            this.stopAt = stopAt;
            this.done = new CountDownLatch(stopAt);
        }
        @Override
        public void actionPerformed(ActionEvent e) {
            Timer t = (Timer) e.getSource();
            seen.add("tick " + (seen.size() + 1) + " " + e.getActionCommand() + " edt " + SwingUtilities.isEventDispatchThread()
                    + " id " + e.getID() + " modifiers " + e.getModifiers());
            if (seen.size() == stopAt) {
                t.stop();
            }
            done.countDown();
        }
    }

    public static void main(String[] args) throws Exception {
        System.out.println("headless " + GraphicsEnvironment.isHeadless());
        System.out.println("main edt " + SwingUtilities.isEventDispatchThread());
        Ticks ticks = new Ticks(3);
        System.out.println("ActionListener isInstance " + ActionListener.class.isInstance(ticks)
                + " EventListener isInstance " + EventListener.class.isInstance(ticks)
                + " assignable " + ActionListener.class.isAssignableFrom(Ticks.class));
        Object o = ticks;
        ActionListener al = (ActionListener) o;
        System.out.println("cast " + (al == ticks));

        Timer timer = new Timer(10, ticks);
        timer.setActionCommand("go");
        timer.setInitialDelay(5);
        System.out.println("timer listeners " + timer.getActionListeners().length + " repeats " + timer.isRepeats()
                + " running " + timer.isRunning());
        timer.start();
        boolean fired = ticks.done.await(30, TimeUnit.SECONDS);
        System.out.println("timer fired " + fired);
        // the dispatch thread's events are in order: the stop above ran before this one
        SwingUtilities.invokeAndWait(() -> {
            for (String s : ticks.seen) {
                System.out.println(s);
            }
            System.out.println("running " + timer.isRunning());
        });

        // a one-shot timer
        CountDownLatch once = new CountDownLatch(1);
        Timer one = new Timer(5, e -> {
            System.out.println("once edt " + SwingUtilities.isEventDispatchThread());
            once.countDown();
        });
        one.setRepeats(false);
        one.start();
        System.out.println("once fired " + once.await(30, TimeUnit.SECONDS));

        final List<String> order = new ArrayList<>();
        SwingUtilities.invokeAndWait(() -> order.add("invokeAndWait edt " + SwingUtilities.isEventDispatchThread()));
        CountDownLatch later = new CountDownLatch(1);
        SwingUtilities.invokeLater(() -> {
            order.add("invokeLater edt " + EventQueue.isDispatchThread());
            SwingUtilities.invokeLater(() -> {
                order.add("nested invokeLater");
                later.countDown();
            });
            order.add("invokeLater returns");
        });
        System.out.println("later ran " + later.await(30, TimeUnit.SECONDS));
        SwingUtilities.invokeAndWait(() -> {
            for (String s : order) {
                System.out.println(s);
            }
        });

        // an exception thrown on the dispatch thread comes back to invokeAndWait's caller
        try {
            SwingUtilities.invokeAndWait(() -> {
                throw new IllegalStateException("from the edt");
            });
        } catch (java.lang.reflect.InvocationTargetException e) {
            System.out.println("invokeAndWait threw " + e.getCause());
        }
        // invokeAndWait on the dispatch thread itself is refused
        SwingUtilities.invokeAndWait(() -> {
            try {
                SwingUtilities.invokeAndWait(() -> { });
            } catch (Error e) {
                System.out.println("nested invokeAndWait: " + e.getMessage());
            } catch (Exception e) {
                System.out.println("nested invokeAndWait: " + e);
            }
        });
        System.out.println("done");
        System.exit(0);
    }
}
