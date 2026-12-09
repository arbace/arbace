package sample;

// An else branch emitted once (doc/classes/SPEC.md §5.8, "An else branch emitted once"; JV5, 2026-12-09): the
// else of o instanceof T t && c, repeated by the converter once per test that leads to it, nested in the
// else branches six deep. Its copies multiply (each level doubles the levels below it): past 20,000
// characters of repeated Java the outermost if emits its else once, after a label its then branch leaves,
// in a method that returns a value (each then branch returns) and in a loop's body (the then branches fall to
// the loop's next turn). The printer folds both back into these ifs.
class OnceElse {
    static int count;

    static String describe(Object o) {
        StringBuilder sb = new StringBuilder();
        if (o instanceof String s0 && s0.length() > 3) {
            sb.append("matched 0");
            return sb.append(s0).toString();
        } else {
            sb.append("level 0, step 0: ").append(o).append('\n');
            sb.append("level 0, step 1: ").append(o).append('\n');
            sb.append("level 0, step 2: ").append(o).append('\n');
            count += 1;
            if (o instanceof Integer s1 && s1 > 3) {
                sb.append("matched 1");
                return sb.append(s1).toString();
            } else {
                sb.append("level 1, step 0: ").append(o).append('\n');
                sb.append("level 1, step 1: ").append(o).append('\n');
                sb.append("level 1, step 2: ").append(o).append('\n');
                count += 2;
                if (o instanceof Long s2 && s2 > 4L) {
                    sb.append("matched 2");
                    return sb.append(s2).toString();
                } else {
                    sb.append("level 2, step 0: ").append(o).append('\n');
                    sb.append("level 2, step 1: ").append(o).append('\n');
                    sb.append("level 2, step 2: ").append(o).append('\n');
                    count += 3;
                    if (o instanceof Double s3 && s3 > 0.5) {
                        sb.append("matched 3");
                        return sb.append(s3).toString();
                    } else {
                        sb.append("level 3, step 0: ").append(o).append('\n');
                        sb.append("level 3, step 1: ").append(o).append('\n');
                        sb.append("level 3, step 2: ").append(o).append('\n');
                        count += 4;
                        if (o instanceof Character s4 && Character.isDigit(s4)) {
                            sb.append("matched 4");
                            return sb.append(s4).toString();
                        } else {
                            sb.append("level 4, step 0: ").append(o).append('\n');
                            sb.append("level 4, step 1: ").append(o).append('\n');
                            sb.append("level 4, step 2: ").append(o).append('\n');
                            count += 5;
                            if (o instanceof Boolean s5 && s5) {
                                sb.append("matched 5");
                                return sb.append(s5).toString();
                            } else {
                                sb.append("level 5, step 0: ").append(o).append('\n');
                                sb.append("level 5, step 1: ").append(o).append('\n');
                                sb.append("level 5, step 2: ").append(o).append('\n');
                                count += 6;
                                if (o instanceof Short s6 && s6 > 7) {
                                    sb.append("matched 6");
                                    return sb.append(s6).toString();
                                } else {
                                    sb.append("level 6, step 0: ").append(o).append('\n');
                                    sb.append("level 6, step 1: ").append(o).append('\n');
                                    sb.append("level 6, step 2: ").append(o).append('\n');
                                    count += 7;
                                    return sb.toString();
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    static String scan(Object[] os) {
        StringBuilder sb = new StringBuilder();
        for (Object o : os) {
            if (o instanceof String s0 && s0.length() > 3) {
                sb.append("matched 0: ").append(s0);
            } else {
                sb.append("level 0, step 0: ").append(o).append('\n');
                sb.append("level 0, step 1: ").append(o).append('\n');
                sb.append("level 0, step 2: ").append(o).append('\n');
                count += 1;
                if (o instanceof Integer s1 && s1 > 3) {
                    sb.append("matched 1: ").append(s1);
                } else {
                    sb.append("level 1, step 0: ").append(o).append('\n');
                    sb.append("level 1, step 1: ").append(o).append('\n');
                    sb.append("level 1, step 2: ").append(o).append('\n');
                    count += 2;
                    if (o instanceof Long s2 && s2 > 4L) {
                        sb.append("matched 2: ").append(s2);
                    } else {
                        sb.append("level 2, step 0: ").append(o).append('\n');
                        sb.append("level 2, step 1: ").append(o).append('\n');
                        sb.append("level 2, step 2: ").append(o).append('\n');
                        count += 3;
                        if (o instanceof Double s3 && s3 > 0.5) {
                            sb.append("matched 3: ").append(s3);
                        } else {
                            sb.append("level 3, step 0: ").append(o).append('\n');
                            sb.append("level 3, step 1: ").append(o).append('\n');
                            sb.append("level 3, step 2: ").append(o).append('\n');
                            count += 4;
                            if (o instanceof Character s4 && Character.isDigit(s4)) {
                                sb.append("matched 4: ").append(s4);
                            } else {
                                sb.append("level 4, step 0: ").append(o).append('\n');
                                sb.append("level 4, step 1: ").append(o).append('\n');
                                sb.append("level 4, step 2: ").append(o).append('\n');
                                count += 5;
                                if (o instanceof Boolean s5 && s5) {
                                    sb.append("matched 5: ").append(s5);
                                } else {
                                    sb.append("level 5, step 0: ").append(o).append('\n');
                                    sb.append("level 5, step 1: ").append(o).append('\n');
                                    sb.append("level 5, step 2: ").append(o).append('\n');
                                    count += 6;
                                    if (o instanceof Short s6 && s6 > 7) {
                                        sb.append("matched 6: ").append(s6);
                                    } else {
                                        sb.append("level 6, step 0: ").append(o).append('\n');
                                        sb.append("level 6, step 1: ").append(o).append('\n');
                                        sb.append("level 6, step 2: ").append(o).append('\n');
                                        count += 7;
                                        if (count > 200) break;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        return sb.toString();
    }
}
