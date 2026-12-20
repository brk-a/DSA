import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;
import java.util.Random;
import java.util.function.BiFunction;

public class ReverseAltKLinkedLists {

    /* **********************************************************************
     * Node
     * **********************************************************************/

    static class Node {
        int val;
        Node next;

        Node(int val) {
            this.val = val;
            this.next = null;
        }

        Node(int val, Node next) {
            this.val = val;
            this.next = next;
        }
    }

    /* **********************************************************************
     * Result
     * **********************************************************************/

    static record Result(
        Node head,
        boolean valid
    ) {}

    /* **********************************************************************
     * Helpers
     * **********************************************************************/

    static boolean validNode(Node node) {
        return node != null;
    }

    static boolean validK(int k) {
        return k > 0;
    }

    static Node node(int val) {
        return new Node(val);
    }

    static Node node(int val, Node next) {
        return new Node(val, next);
    }

    /**
     * Reverses the first k nodes, leaves the next k unchanged,
     * then repeats on the remaining list.
     *
     * Time: O(n)
     * Space: O(n / k) recursion stack
     */
    static Result reverseAltKLinkedListsRecursion(
        Node head,
        int k
    ) {
        if (!validNode(head) || !validK(k)) {
            return new Result(head, false);
        }

        Node current = head;
        Node previous = null;
        Node next = null;
        int count = 0;

        while (
            current != null
            && count < k
        ) {
            next = current.next;
            current.next = previous;
            previous = current;
            current = next;
            count++;
        }

        /*
         * Skip the next k nodes without reversing them.
         */
        Node skippedTail = current;

        for (
            int i = 0;
            i < k
            && skippedTail != null;
            i++
        ) {
            skippedTail = skippedTail.next;
        }

        if (skippedTail != null) {
            Result remaining =
                reverseAltKLinkedListsRecursion(
                    skippedTail,
                    k
                );

            current.next = remaining.head();
        }

        return new Result(previous, true);
    }

    /**
     * Iterative implementation.
     *
     * Processes 2k nodes per outer iteration:
     * reverse the first k, skip the next k.
     *
     * Time: O(n)
     * Space: O(1)
     */
    static Result reverseAltKLinkedListsIteration(
        Node head,
        int k
    ) {
        if (!validNode(head) || !validK(k)) {
            return new Result(head, false);
        }

        Node current = head;
        Node previousTail = null;
        Node newHead = null;

        while (current != null) {
            /*
             * Reverse the next k nodes.
             */
            Node segmentHead = current;
            Node previous = null;

            for (
                int i = 0;
                i < k
                && current != null;
                i++
            ) {
                Node next = current.next;
                current.next = previous;
                previous = current;
                current = next;
            }

            /*
             * Connect the reversed segment.
             */
            if (previousTail == null) {
                newHead = previous;
            } else {
                previousTail.next = previous;
            }

            /*
             * The original first node is now the tail
             * of the reversed segment.
             */
            previousTail = segmentHead;

            /*
             * Skip the next k nodes unchanged.
             */
            Node skippedTail = current;

            for (
                int i = 0;
                i < k
                && skippedTail != null;
                i++
            ) {
                previousTail = skippedTail;
                skippedTail = skippedTail.next;
            }

            /*
             * Connect the skipped segment, if any.
             */
            if (current != null) {
                previousTail.next = current;
            }
        }

        return new Result(newHead, true);
    }

    /* **********************************************************************
     * List Helpers
     * **********************************************************************/

    static Node buildList(int... values) {
        Node head = null;
        Node tail = null;

        for (int value : values) {
            Node current = node(value);

            if (head == null) {
                head = current;
                tail = current;
            } else {
                tail.next = current;
                tail = current;
            }
        }

        return head;
    }

    static ArrayList<Integer> toValues(Node head) {
        ArrayList<Integer> values =
            new ArrayList<>();

        Node current = head;

        while (current != null) {
            values.add(current.val);
            current = current.next;
        }

        return values;
    }

    static boolean hasCycle(Node head) {
        Node slow = head;
        Node fast = head;

        while (
            fast != null
            && fast.next != null
        ) {
            slow = slow.next;
            fast = fast.next.next;

            if (slow == fast) {
                return true;
            }
        }

        return false;
    }

    static int[] expectedAltK(
        int[] input,
        int k
    ) {
        int[] result =
            input.clone();

        int index = 0;

        while (index < result.length) {
            int reverseEnd =
                Math.min(
                    index + k,
                    result.length
                );

            reverseRange(
                result,
                index,
                reverseEnd - 1
            );

            index += 2 * k;
        }

        return result;
    }

    static void reverseRange(
        int[] values,
        int left,
        int right
    ) {
        while (left < right) {
            int temporary =
                values[left];

            values[left] = values[right];
            values[right] = temporary;

            left++;
            right--;
        }
    }

    /* **********************************************************************
     * Test Harness
     * **********************************************************************/

    static class TestCase {
        final String id;
        final int[] input;
        final int k;
        final String description;

        TestCase(
            String id,
            int[] input,
            int k,
            String description
        ) {
            this.id = id;
            this.input = input;
            this.k = k;
            this.description = description;
        }
    }

    @FunctionalInterface
    interface Algorithm {
        Result solve(
            Node head,
            int k
        );
    }

    static class MethodCase {
        final String name;
        final Algorithm algorithm;

        MethodCase(
            String name,
            Algorithm algorithm
        ) {
            this.name = name;
            this.algorithm = algorithm;
        }
    }

    static void runTests(
        MethodCase method,
        List<TestCase> tests
    ) {
        printSeparator();
        System.out.println(method.name);
        printSeparator();

        int passed = 0;
        int failed = 0;

        for (TestCase test : tests) {
            Node head =
                buildList(test.input);

            int[] expected =
                expectedAltK(test.input, test.k);

            try {
                Result actual =
                    method.algorithm.solve(
                        head,
                        test.k
                    );

                boolean success =
                    toValues(actual.head()).equals(
                        toIntegerList(expected)
                    )
                    && !hasCycle(actual.head());

                if (success) {
                    passed++;

                    System.out.printf(
                        "PASS %s (%s)%n",
                        test.id,
                        test.description
                    );

                    System.out.println(
                        "  result = "
                            + toValues(actual.head())
                    );
                } else {
                    failed++;

                    System.out.printf(
                        "FAIL %s (%s)%n",
                        test.id,
                        test.description
                    );

                    System.out.println(
                        "  expected = "
                            + Arrays.toString(expected)
                    );

                    System.out.println(
                        "  actual   = "
                            + toValues(actual.head())
                    );
                }
            } catch (Exception ex) {
                failed++;

                System.out.printf(
                    "FAIL %s (%s)%n",
                    test.id,
                    test.description
                );

                System.out.println(
                    "  exception = "
                        + ex
                );
            }
        }

        printResults(
            passed,
            failed,
            tests.size()
        );
    }

    static void runCrossCheckTests(
        List<MethodCase> methods,
        List<TestCase> tests
    ) {
        printSeparator();
        System.out.println("Cross-Algorithm Tests");
        printSeparator();

        int passed = 0;
        int failed = 0;

        for (TestCase test : tests) {
            boolean success = true;
            ArrayList<ArrayList<Integer>> results =
                new ArrayList<>();

            int[] expected =
                expectedAltK(test.input, test.k);

            for (MethodCase method : methods) {
                Node head =
                    buildList(test.input);

                Result result =
                    method.algorithm.solve(
                        head,
                        test.k
                    );

                ArrayList<Integer> values =
                    toValues(result.head());

                results.add(values);

                if (
                    !values.equals(
                        toIntegerList(expected)
                    )
                    || hasCycle(result.head())
                ) {
                    success = false;
                }
            }

            if (success) {
                passed++;

                System.out.printf(
                    "PASS %s (%s)%n",
                    test.id,
                    test.description
                );
            } else {
                failed++;

                System.out.printf(
                    "FAIL %s (%s)%n",
                    test.id,
                    test.description
                );

                System.out.println(
                    "  results = "
                        + results
                );
            }
        }

        printResults(
            passed,
            failed,
            tests.size()
        );
    }

    static void runInvalidInputTests(
        List<MethodCase> methods
    ) {
        printSeparator();
        System.out.println("Invalid Input Tests");
        printSeparator();

        int passed = 0;
        int failed = 0;

        for (MethodCase method : methods) {
            Result result =
                method.algorithm.solve(
                    null,
                    3
                );

            if (
                !result.valid()
                && result.head() == null
            ) {
                passed++;

                System.out.printf(
                    "PASS I1 - %s rejects null head%n",
                    method.name
                );
            } else {
                failed++;

                System.out.printf(
                    "FAIL I1 - %s accepts null head%n",
                    method.name
                );
            }

            Node head =
                buildList(1, 2, 3);

            result =
                method.algorithm.solve(
                    head,
                    0
                );

            if (
                !result.valid()
                && toValues(result.head()).equals(
                    List.of(1, 2, 3)
                )
            ) {
                passed++;

                System.out.printf(
                    "PASS I2 - %s rejects k = 0%n",
                    method.name
                );
            } else {
                failed++;

                System.out.printf(
                    "FAIL I2 - %s accepts k = 0%n",
                    method.name
                );
            }

            head =
                buildList(1, 2, 3);

            result =
                method.algorithm.solve(
                    head,
                    -2
                );

            if (
                !result.valid()
                && toValues(result.head()).equals(
                    List.of(1, 2, 3)
                )
            ) {
                passed++;

                System.out.printf(
                    "PASS I3 - %s rejects negative k%n",
                    method.name
                );
            } else {
                failed++;

                System.out.printf(
                    "FAIL I3 - %s accepts negative k%n",
                    method.name
                );
            }
        }

        printResults(
            passed,
            failed,
            passed + failed
        );
    }

    /* **********************************************************************
     * Randomised Tests
     * **********************************************************************/

    static void runRandomisedTests(
        List<MethodCase> methods,
        int iterations
    ) {
        printSeparator();
        System.out.println("Randomised Cross Checks");
        printSeparator();

        Random random =
            new Random(20261202L);

        for (
            int iteration = 1;
            iteration <= iterations;
            iteration++
        ) {
            int size =
                random.nextInt(50) + 1;

            int k =
                random.nextInt(10) + 1;

            int[] values =
                new int[size];

            for (int i = 0; i < size; i++) {
                values[i] =
                    random.nextInt(201) - 100;
            }

            int[] expected =
                expectedAltK(values, k);

            for (MethodCase method : methods) {
                Node head =
                    buildList(values);

                Result result =
                    method.algorithm.solve(
                        head,
                        k
                    );

                boolean success =
                    toValues(result.head()).equals(
                        toIntegerList(expected)
                    )
                    && !hasCycle(result.head());

                if (!success) {
                    System.out.println(
                        "Randomised test FAILED"
                    );

                    System.out.println(
                        "iteration = "
                            + iteration
                    );

                    System.out.println(
                        "algorithm = "
                            + method.name
                    );

                    System.out.println(
                        "input = "
                            + Arrays.toString(values)
                    );

                    System.out.println(
                        "k = "
                            + k
                    );

                    System.out.println(
                        "expected = "
                            + Arrays.toString(expected)
                    );

                    System.out.println(
                        "actual = "
                            + toValues(result.head())
                    );

                    return;
                }
            }
        }

        System.out.printf(
            "All %d randomised tests passed.%n%n",
            iterations
        );
    }

    static ArrayList<Integer> toIntegerList(
        int[] values
    ) {
        ArrayList<Integer> result =
            new ArrayList<>();

        for (int value : values) {
            result.add(value);
        }

        return result;
    }

    /* **********************************************************************
     * Test Data
     * **********************************************************************/

    static List<TestCase> buildTests() {
        List<TestCase> tests =
            new ArrayList<>();

        tests.add(
            new TestCase(
                "A1",
                new int[]{1, 2, 3, 4, 5, 6, 7, 8},
                3,
                "standard k = 3"
            )
        );

        tests.add(
            new TestCase(
                "A2",
                new int[]{1, 2, 3, 4, 5, 6},
                2,
                "standard k = 2"
            )
        );

        tests.add(
            new TestCase(
                "A3",
                new int[]{1, 2, 3, 4, 5, 6, 7, 8},
                1,
                "k = 1 leaves list unchanged"
            )
        );

        tests.add(
            new TestCase(
                "A4",
                new int[]{1, 2, 3, 4, 5, 6, 7, 8},
                4,
                "k equals half the list"
            )
        );

        tests.add(
            new TestCase(
                "A5",
                new int[]{1, 2, 3, 4, 5, 6, 7, 8},
                8,
                "k equals list length"
            )
        );

        tests.add(
            new TestCase(
                "A6",
                new int[]{1, 2, 3, 4, 5, 6, 7, 8},
                10,
                "k exceeds list length"
            )
        );

        tests.add(
            new TestCase(
                "B1",
                new int[]{1, 2, 3, 4, 5},
                3,
                "partial skipped group"
            )
        );

        tests.add(
            new TestCase(
                "B2",
                new int[]{1, 2, 3, 4, 5, 6, 7},
                3,
                "partial reversed group"
            )
        );

        tests.add(
            new TestCase(
                "B3",
                new int[]{1},
                3,
                "single-node list"
            )
        );

        tests.add(
            new TestCase(
                "B4",
                new int[]{1, 2},
                3,
                "two-node list"
            )
        );

        tests.add(
            new TestCase(
                "B5",
                new int[]{7, 7, 7, 7, 7, 7},
                2,
                "duplicate values"
            )
        );

        tests.add(
            new TestCase(
                "B6",
                new int[]{-5, -4, -3, -2, -1, 0},
                2,
                "negative values"
            )
        );

        return tests;
    }

    /* **********************************************************************
     * Output Helpers
     * **********************************************************************/

    static void printSeparator() {
        System.out.println(
            "============================================================"
        );
    }

    static void printResults(
        int passed,
        int failed,
        int total
    ) {
        System.out.println();

        System.out.printf(
            "Results: %d passed, %d failed, %d total%n",
            passed,
            failed,
            total
        );

        System.out.println();
    }

    /* **********************************************************************
     * Main Test Suite
     * **********************************************************************/

    public static void main(String[] args) {
        System.out.println(
            "############################################################"
        );

        System.out.println(
            "############### REVERSE ALT K LINKED LISTS #################"
        );

        System.out.println(
            "############################################################"
        );

        System.out.println();

        List<MethodCase> methods =
            List.of(
                new MethodCase(
                    "Recursion",
                    ReverseAltKLinkedLists
                        ::reverseAltKLinkedListsRecursion
                ),
                new MethodCase(
                    "Iteration",
                    ReverseAltKLinkedLists
                        ::reverseAltKLinkedListsIteration
                )
            );

        List<TestCase> tests =
            buildTests();

        for (MethodCase method : methods) {
            runTests(method, tests);
        }

        runCrossCheckTests(methods, tests);
        runInvalidInputTests(methods);
        runRandomisedTests(methods, 5000);
    }
}
