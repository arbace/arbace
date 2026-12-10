package repro;

// the control of PreStepOperand: a post-step operand, and a step written as a statement before a subtraction, which must stay
// one (a pre-step on the left of a subtraction is no control: the step and its read are adjacent in either spelling)
public class PreStepOperandControl {
    static int post(int i1, int i3) {
        i3 += i1++;
        return i3 + i1;
    }

    static int apart(int i, int y) {
        i--;
        int x = y - i;
        return x + i;
    }
}
