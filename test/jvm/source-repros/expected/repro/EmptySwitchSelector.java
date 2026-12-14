package repro;

public class EmptySwitchSelector {
    static int n;

    static void array(int[] arr) {
        int i = -1;

        try {
            switch (arr[--i]) {};
            throw new Error("oops");
        } catch (ArrayIndexOutOfBoundsException var3) {
        }
    }

    static void sum(int[] arr) {
        switch (n + arr.length) {};
        n++;
    }

    static void chars(char[] cs) {
        switch (cs[0]) {};
    }
}
