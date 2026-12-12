import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;
import java.util.Random;
import java.util.function.BiFunction;

public class PartitionAroundValueLinkedList {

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
     * Partitions the list into:
     *
     * values < target,
     * values == target,
     * values > target.
     *
     * The relative order within each partition is preserved.
     *
     * Time: O(n)
     * Space: O(1)
     */
    static Result partitionAroundValue(
        Node head,
        int target
    ) {
        if (!validNode(head)) {
            return new Result(null, false);
        }

        Node lessDummy = node(0);
        Node equalDummy = node(0);
        Node greaterDummy = node(0);

        Node less = lessDummy;
        Node equal = equalDummy;
        Node greater = greaterDummy;

        Node current = head;

        while (current != null) {
            if (current.val < target) {
                less.next = current;
                less = less.next;
            } else if (current.val == target) {
                equal.next = current;
                equal = equal.next;
            } else {
                greater.next = current;
                greater = greater.next;
            }

            current = current.next;
        }

        /*
         * Terminate every partition before joining them.
         */
        greater.next = null;
        equal.next = greaterDummy.next;
        less.next = equalDummy.next;

        Node newHead =
            lessDummy.next != null
                ? lessDummy.next
                : equalDummy.next;

        if (newHead == null) {
            newHead = greaterDummy.next;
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

    static boolean isCorrectPartition(
        ArrayList<Integer> original,
        ArrayList<Integer> partitioned,
        int target
    ) {
        ArrayList<Integer> less =
            new ArrayList<>();
        ArrayList<Integer> equal =
            new ArrayList<>();
        ArrayList<Integer> greater =
            new ArrayList<>();

        for (int value : original) {
            if (value < target) {
                less.add(value);
            } else if (value == target) {
                equal.add(value);
            } else {
                greater.add(value);
            }
        }

        ArrayList<Integer> expected =
            new ArrayList<>();

        expected.addAll(less);
        expected.addAll(equal);
        expected.addAll(greater);

        return partitioned.equals(expected);
    }

    /* **********************************************************************
     * Test Harness
     * **********************************************************************/

    static class TestCase {
        final String id;
        final int[] values;
        final int target;
        final int[] expected;
        final boolean expectedValid;
        final String description;

        TestCase(
            String id,
            int[] values,
            int target,
            int[] expected,
            boolean expectedValid,
            String description
        ) {
            this.id = id;
            this.values = values;
            this.target = target;
            this.expected = expected;
            this.expectedValid = expectedValid;
            this.description = description;
        }
    }

    @FunctionalInterface
    interface Algorithm {
        Result solve(
            Node head,
            int target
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
            Node input =
                buildList(test.values);

            try {
                Result actual =
                    method.algorithm.solve(
                        input,
                        test.target
                    );

                boolean success =
                    actual.valid()
                        == test.expectedValid
                    && toValues(actual.head()).equals(
                        toIntegerList(test.expected)
                    )
                    && !hasCycle(actual.head())
                    && isCorrectPartition(
                        toIntegerList(test.values),
                        toValues(actual.head()),
                        test.target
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
                            + ", target = "
                            + test.target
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

    static void runInvalidInputTests(
        MethodCase method
    ) {
        printSeparator();
        System.out.println("Invalid Input Tests");
        printSeparator();

        int passed = 0;
        int failed = 0;

        Result result =
            method.solve(null, 5);

        if (
            !result.valid()
            && result.head() == null
        ) {
            passed++;

            System.out.println(
                "PASS I1 - rejects null head"
            );
        } else {
            failed++;

            System.out.println(
                "FAIL I1 - accepts null head"
            );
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
        MethodCase method,
        int iterations
    ) {
        printSeparator();
        System.out.println("Randomised Tests");
        printSeparator();

        Random random =
            new Random(20261129L);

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
                    random.nextInt(201) - 100;
            }

            int target =
                random.nextInt(201) - 100;

            Node input =
                buildList(values);

            Result result =
                method.solve(input, target);

            boolean success =
                result.valid()
                && isCorrectPartition(
                    toIntegerList(values),
                    toValues(result.head()),
                    target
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
                    "input = "
                        + Arrays.toString(values)
                );

                System.out.println(
                    "target = "
                        + target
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
                "B1",
                new int[]{1, 4, 3, 2, 5, 2},
                3,
                new int[]{1, 2, 2, 3, 4, 5},
                true,
                "mixed less, equal, and greater values"
            )
        );

        tests.add(
            new TestCase(
                "B2",
                new int[]{5, 9, 2, 8, 1, 6},
                5,
                new int[]{2, 1, 5, 9, 8, 6},
                true,
                "pivot appears once"
            )
        );

        tests.add(
            new TestCase(
                "B3",
                new int[]{3, 1, 2},
                5,
                new int[]{3, 1, 2},
                true,
                "all values less than target"
            )
        );

        tests.add(
            new TestCase(
                "B4",
                new int[]{7, 8, 9},
                5,
                new int[]{7, 8, 9},
                true,
                "all values greater than target"
            )
        );

        tests.add(
            new TestCase(
                "S1",
                new int[]{4},
                4,
                new int[]{4},
                true,
                "single equal node"
            )
        );

        tests.add(
            new TestCase(
                "S2",
                new int[]{2, 4, 6, 4},
                4,
                new int[]{2, 4, 4, 6},
                true,
                "duplicate equal values"
            )
        );

        tests.add(
            new TestCase(
                "S3",
                new int[]{-5, 0, 5},
                0,
                new int[]{-5, 0, 5},
                true,
                "negative, zero, and positive values"
            )
        );

        tests.add(
            new TestCase(
                "S4",
                new int[]{1, 2, 3},
                10,
                new int[]{1, 2, 3},
                true,
                "target greater than every value"
            )
        );

        tests.add(
            new TestCase(
                "E1",
                new int[]{},
                5,
                new int[]{},
                false,
                "empty list"
            )
        );

        tests.add(
            new TestCase(
                "E2",
                null,
                5,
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
            "########### PARTITION AROUND VALUE LINKED LIST #############"
        );

        System.out.println(
            "############################################################"
        );

        System.out.println();

        MethodCase method =
            new MethodCase(
                "Three Stable Partitions",
                PartitionAroundValueLinkedList
                    ::partitionAroundValue
            );

        List<TestCase> tests =
            buildTests();

        runTests(method, tests);
        runInvalidInputTests(method);
        runRandomisedTests(method, 5000);
    }
}
