package demo.beans;

import java.awt.Dimension;
import java.awt.GraphicsEnvironment;
import java.awt.Insets;
import java.awt.geom.AffineTransform;
import java.awt.geom.Point2D;
import java.beans.PropertyEditor;
import java.beans.PropertyEditorManager;
import java.io.File;
import javax.swing.KeyStroke;
import javax.swing.filechooser.FileNameExtensionFilter;

// A32's sample: the parts of java.desktop G4's run and G2's tests use, headless.
public class Main {
    static void editor(Class<?> type, String text) {
        PropertyEditor ed = PropertyEditorManager.findEditor(type);
        ed.setAsText(text);
        System.out.println(type.getName() + " editor " + ed.getClass().getName() + ": " + ed.getValue()
                + " (" + ed.getJavaInitializationString() + ")");
    }

    public static void main(String[] args) {
        System.out.println("headless " + GraphicsEnvironment.isHeadless());
        editor(Integer.TYPE, "42");
        editor(Boolean.TYPE, "True");
        editor(Double.TYPE, "2.5");
        editor(Long.TYPE, "-7");
        System.out.println("no editor for Main: " + (PropertyEditorManager.findEditor(Main.class) == null));
        Dimension d = new Dimension(3, 4);
        d.setSize(5.5, 6.5);
        System.out.println(d + " " + d.equals(new Dimension(6, 7)));
        System.out.println(new Insets(1, 2, 3, 4));
        AffineTransform t = AffineTransform.getTranslateInstance(2, 3);
        t.scale(2, 2);
        System.out.println(t.transform(new Point2D.Double(1, 1), null) + " " + t.getType());
        KeyStroke k = KeyStroke.getKeyStroke(83, 128);
        System.out.println("keystroke " + k.getKeyCode() + " " + k.getModifiers() + " " + k.isOnKeyRelease()
                + " same " + (k == KeyStroke.getKeyStroke(83, 128)));
        FileNameExtensionFilter f = new FileNameExtensionFilter("Ghidra files", "gzf", "rep");
        System.out.println(f.getDescription() + " " + f.accept(new File("a.GZF")) + " " + f.accept(new File("a.txt")));
    }
}
