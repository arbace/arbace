package demo.rbprops;

import java.util.ListResourceBundle;

/** A class bundle: getBundle's java.class format finds it before demo/rbprops/Both.properties. */
public class Both extends ListResourceBundle {
    @Override
    protected Object[][] getContents() {
        return new Object[][] {{"source", "the class"}};
    }
}
