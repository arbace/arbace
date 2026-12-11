package repro;

// the decompiler route's t05892 (patch 0010): switch (e) { } on an int expression that is no statement expression, which javac
// compiles to e's evaluation and a pop; printed int var10000 = e; it compiled to a store
public class EmptySwitchSelector {
    static int n;

    static void array(int[] arr) {
        int i = -1;
        try {
            switch (arr[--i]) {}
            throw new Error("oops");
        } catch (ArrayIndexOutOfBoundsException ex) {
        }
    }

    static void sum(int[] arr) {
        switch (n + arr.length) {}
        n++;
    }

    static void chars(char[] cs) {
        switch (cs[0]) {}
    }
}
