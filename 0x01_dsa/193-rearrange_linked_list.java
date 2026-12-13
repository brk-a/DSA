import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;
import java.util.Random;
import java.util.function.Function;

public class RearrangeLinkedList {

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

    static Node node(int val) {
        return new Node(val);
    }

    static Node node(int val, Node next) {
        return new Node(val, next);
    }

    /**
     * Rearranges the list in place:
     *
     * L0 -> L1 -> ... -> Ln
     * becomes
     * L0 -> Ln -> L1 -> Ln-1 -> ...
     *
     * Uses fast/slow pointers, reverses the second half,
     * then interleaves the two halves.
     *
     * Time: O(n)
     * Extra space: O(1)
     */
    static Result rearrangeLinkedListReverseSecondHalf(
        Node head
    ) {
        if (!validNode(head)) {
            return new Result(null, false);
        }

        if (!validNode(head.next)) {
            return new Result(head, true);
        }

        /*
         * slow ends at the last node of the first half.
         */
        Node slow = head;
        Node fast = head;

        while (
            fast.next != null
            && fast.next.next != null
        ) {
            slow = slow.next;
            fast = fast.next.next;
        }

        Node firstHalf = head;
        Node secondHalf =
            reverseLinkedList(slow.next);

        slow.next = null;

        Node current = secondHalf;

        while (current != null) {
            Node firstNext = firstHalf.next;
            Node secondNext = current.next;

            firstHalf.next = current;
            current.next = firstNext;

            firstHalf = firstNext;
            current = secondNext;
        }

        return new Result(head, true);
    }

    /**
     * Two-loop rearrangement.
     *
     * Loop 1: count the nodes, split the list, and reverse
     * the second half.
     *
     * Loop 2: interleave the first half with the reversed
     * second half.
     *
     * Time: O(n)
     * Extra space: O(1)
     */
    static Result rearrangeLinkedListTwoLoops(
        Node head
    ) {
        if (!validNode(head)) {
            return new Result(null, false);
        }

        if (!validNode(head.next)) {
            return new Result(head, true);
        }

        int length = 1;
        Node current = head;

        while (current.next != null) {
            length++;
            current = current.next;
        }

        int firstHalfLength =
            (length + 1) / 2;

        Node firstHalfTail = head;

        for (int i = 1; i < firstHalfLength; i++) {
            firstHalfTail = firstHalfTail.next;
        }

        Node secondHalf =
            reverseLinkedList(
                firstHalfTail.next
            );

        firstHalfTail.next = null;

        Node firstHalf = head;
        Node second = secondHalf;

        while (second != null) {
            Node firstNext = firstHalf.next;
            Node secondNext = second.next;

            firstHalf.next = second;
            second.next = firstNext;

            firstHalf = firstNext;
            second = secondNext;
        }

        return new Result(head, true);
    }

    /**
     * Reverses a singly linked list in place.
     *
     * Time: O(n)
     * Space: O(1)
     */
    static Node reverseLinkedList(Node head) {
        if (!validNode(head)) {
            return null;
        }

        Node previous = null;
        Node current = head;

        while (current != null) {
            Node next = current.next;

            current.next = previous;
            previous = current;
            current = next;
        }

        return previous;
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

    static ArrayList<Node> toNodes(Node head) {
        ArrayList<Node> nodes =
            new ArrayList<>();

        Node current = head;

        while (current != null) {
            nodes.add(current);
            current = current.next;
        }

        return nodes;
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

    static boolean containsSameNodes(
        Node original,
        Node rearranged
    ) {
        ArrayList<Node> originalNodes =
            toNodes(original);

        ArrayList<Node> rearrangedNodes =
            toNodes(rearranged);

        if (
            originalNodes.size()
            != rearrangedNodes.size()
        ) {
            return false;
        }

        for (Node node : rearrangedNodes) {
            if (!originalNodes.contains(node)) {
                return false;
            }
        }

        return true;
    }

    /* **********************************************************************
     * Test Harness
     * **********************************************************************/

    static class TestCase {
        final String id;
        final int[] values;
        final int[] expected;
        final boolean expectedValid;
        final String description;

        TestCase(
            String id,
            int[] values,
            int[] expected,
            boolean expectedValid,
            String description
        ) {
            this.id = id;
            this.values = values;
            this.expected = expected;
            this.expectedValid = expectedValid;
            this.description = description;
        }
    }

    @FunctionalInterface
    interface Algorithm {
        Result solve(Node head);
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
            Node input =
                buildList(test.values);

            try {
                Result actual =
                    method.algorithm.solve(input);

                boolean success =
                    actual.valid()
                        == test.expectedValid
                    && toValues(actual.head()).equals(
                        toIntegerList(test.expected)
                    )
                    && !hasCycle(actual.head())
                    && containsSameNodes(
                        input,
                        actual.head()
                    );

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
                        "  input    = "
                            + Arrays.toString(test.values)
                    );

                    System.out.println(
                        "  expected = "
                            + Arrays.toString(test.expected)
                            + ", valid = "
                            + test.expectedValid
                    );

                    System.out.println(
                        "  actual   = "
                            + toValues(actual.head())
                            + ", valid = "
                            + actual.valid()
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

            for (MethodCase method : methods) {
                Node input =
                    buildList(test.values);

                Result result =
                    method.algorithm.solve(input);

                ArrayList<Integer> values =
                    toValues(result.head());

                results.add(values);

                if (
                    result.valid()
                        != test.expectedValid
                    || !values.equals(
                        toIntegerList(test.expected)
                    )
                    || hasCycle(result.head())
                    || !containsSameNodes(
                        input,
                        result.head()
                    )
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
                method.algorithm.solve(null);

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
            new Random(20261128L);

        for (
            int iteration = 1;
            iteration <= iterations;
            iteration++
        ) {
            int length =
                random.nextInt(100) + 1;

            int[] values =
                new int[length];

            for (int i = 0; i < length; i++) {
                values[i] =
                    random.nextInt(2001) - 1000;
            }

            int[] expected =
                rearrangeArray(values);

            for (MethodCase method : methods) {
                Node input =
                    buildList(values);

                Result result =
                    method.algorithm.solve(input);

                boolean success =
                    result.valid()
                    && toValues(result.head()).equals(
                        toIntegerList(expected)
                    )
                    && !hasCycle(result.head())
                    && containsSameNodes(
                        input,
                        result.head()
                    );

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
                        "expected = "
                            + Arrays.toString(expected)
                    );

                    System.out.println(
                        "actual = "
                            + toValues(result.head())
                    );

                    System.out.println(
                        "valid = "
                            + result.valid()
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

    static int[] rearrangeArray(int[] values) {
        int[] rearranged =
            new int[values.length];

        int left = 0;
        int right = values.length - 1;
        int index = 0;

        while (left < right) {
            rearranged[index++] = values[left++];
            rearranged[index++] = values[right--];
        }

        if (left == right) {
            rearranged[index] = values[left];
        }

        return rearranged;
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
                "B1",
                new int[]{1, 2, 3, 4},
                new int[]{1, 4, 2, 3},
                true,
                "even-length list"
            )
        );

        tests.add(
            new TestCase(
                "B2",
                new int[]{1, 2, 3, 4, 5},
                new int[]{1, 5, 2, 4, 3},
                true,
                "odd-length list"
            )
        );

        tests.add(
            new TestCase(
                "B3",
                new int[]{1, 2, 3, 4, 5, 6},
                new int[]{1, 6, 2, 5, 3, 4},
                true,
                "longer even-length list"
            )
        );

        tests.add(
            new TestCase(
                "S1",
                new int[]{42},
                new int[]{42},
                true,
                "single-node list"
            )
        );

        tests.add(
            new TestCase(
                "S2",
                new int[]{1, 2},
                new int[]{1, 2},
                true,
                "two-node list"
            )
        );

        tests.add(
            new TestCase(
                "S3",
                new int[]{1, 2, 3},
                new int[]{1, 3, 2},
                true,
                "three-node list"
            )
        );

        tests.add(
            new TestCase(
                "S4",
                new int[]{7, 7, 7, 7},
                new int[]{7, 7, 7, 7},
                true,
                "duplicate values"
            )
        );

        tests.add(
            new TestCase(
                "S5",
                new int[]{-5, 0, 5, 10},
                new int[]{-5, 10, 0, 5},
                true,
                "negative and positive values"
            )
        );

        tests.add(
            new TestCase(
                "E1",
                new int[]{},
                new int[]{},
                false,
                "empty list"
            )
        );

        tests.add(
            new TestCase(
                "E2",
                null,
                new int[]{},
                false,
                "null list"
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
            "################ REARRANGE LINKED LIST #####################"
        );

        System.out.println(
            "############################################################"
        );

        System.out.println();

        List<MethodCase> methods =
            List.of(
                new MethodCase(
                    "Reverse Second Half",
                    RearrangeLinkedList
                        ::rearrangeLinkedListReverseSecondHalf
                ),
                new MethodCase(
                    "Two Loops",
                    RearrangeLinkedList
                        ::rearrangeLinkedListTwoLoops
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
