import java.util.ArrayList;
import java.util.Arrays;
import java.util.HashSet;
import java.util.List;
import java.util.Random;
import java.util.Set;
import java.util.function.Function;

public class RemoveLoopLinkedList {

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
     * Removes a loop using a HashSet of node identities.
     *
     * When a node is encountered twice, its predecessor is
     * the final node of the acyclic list.
     *
     * Time: O(n)
     * Space: O(n)
     */
    static Result removeLoopLinkedListHashing(Node head) {
        if (!validNode(head)) {
            return new Result(null, false);
        }

        Set<Node> visited = new HashSet<>();

        Node current = head;
        Node previous = null;

        while (current != null) {
            if (visited.contains(current)) {
                previous.next = null;
                return new Result(head, true);
            }

            visited.add(current);
            previous = current;
            current = current.next;
        }

        return new Result(head, true);
    }

    /**
     * Removes a loop using Floyd’s tortoise-and-hare algorithm.
     *
     * Phase 1: detect a meeting point.
     * Phase 2: find the cycle start.
     * Phase 3: set the predecessor of the cycle start to null.
     *
     * Time: O(n)
     * Space: O(1)
     */
    static Result removeLoopLinkedListFloydAlgo(Node head) {
        if (!validNode(head)) {
            return new Result(null, false);
        }

        Node slow = head;
        Node fast = head;

        while (
            fast != null
            && fast.next != null
        ) {
            slow = slow.next;
            fast = fast.next.next;

            if (slow == fast) {
                removeCycle(head, slow);
                return new Result(head, true);
            }
        }

        return new Result(head, true);
    }

    static void removeCycle(
        Node head,
        Node meetingPoint
    ) {
        Node slow = head;

        /*
         * Find the cycle start.
         */
        while (slow != meetingPoint) {
            slow = slow.next;
            meetingPoint = meetingPoint.next;
        }

        /*
         * Find the node immediately before the cycle start.
         */
        Node beforeCycleStart = slow;

        while (beforeCycleStart.next != slow) {
            beforeCycleStart = beforeCycleStart.next;
        }

        beforeCycleStart.next = null;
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

    static ArrayList<Node> collectAcyclicNodes(Node head) {
        ArrayList<Node> nodes =
            new ArrayList<>();

        Set<Node> visited =
            new HashSet<>();

        Node current = head;

        while (
            current != null
            && visited.add(current)
        ) {
            nodes.add(current);
            current = current.next;
        }

        return nodes;
    }

    static Node createCycle(
        int[] values,
        int cycleEntryIndex
    ) {
        if (
            values == null
            || values.length == 0
            || cycleEntryIndex < 0
            || cycleEntryIndex >= values.length
        ) {
            return null;
        }

        Node head = buildList(values);
        ArrayList<Node> nodes =
            collectAcyclicNodes(head);

        Node tail =
            nodes.get(nodes.size() - 1);

        tail.next =
            nodes.get(cycleEntryIndex);

        return head;
    }

    static Node createSelfLoop(int value) {
        Node current = node(value);
        current.next = current;
        return current;
    }

    static ArrayList<Integer> toValues(Node head) {
        ArrayList<Integer> values =
            new ArrayList<>();

        Set<Node> visited =
            new HashSet<>();

        Node current = head;

        while (
            current != null
            && visited.add(current)
        ) {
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

    /* **********************************************************************
     * Test Harness
     * **********************************************************************/

    static class TestCase {
        final String id;
        final Node head;
        final int[] expectedValues;
        final boolean expectedValid;
        final String description;

        TestCase(
            String id,
            Node head,
            int[] expectedValues,
            boolean expectedValid,
            String description
        ) {
            this.id = id;
            this.head = head;
            this.expectedValues = expectedValues;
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
            try {
                Result actual =
                    method.algorithm.solve(test.head);

                boolean success =
                    actual.valid()
                        == test.expectedValid
                    && toValues(actual.head()).equals(
                        toIntegerList(test.expectedValues)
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
                            + Arrays.toString(test.expectedValues)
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
                Result result =
                    method.algorithm.solve(test.head);

                ArrayList<Integer> values =
                    toValues(result.head());

                results.add(values);

                if (
                    result.valid()
                        != test.expectedValid
                    || !values.equals(
                        toIntegerList(test.expectedValues)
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
                    random.nextInt(2001) - 1000;
            }

            boolean shouldHaveCycle =
                random.nextBoolean();

            int cycleEntryIndex =
                random.nextInt(length);

            Node head;

            if (shouldHaveCycle) {
                head = createCycle(
                    values,
                    cycleEntryIndex
                );
            } else {
                head = buildList(values);
            }

            int[] expectedValues =
                values;

            for (MethodCase method : methods) {
                Result result =
                    method.algorithm.solve(head);

                boolean success =
                    result.valid()
                    && toValues(result.head()).equals(
                        toIntegerList(expectedValues)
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
                        "cycle entry = "
                            + cycleEntryIndex
                    );

                    System.out.println(
                        "expected = "
                            + Arrays.toString(expectedValues)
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
                buildList(1, 2, 3, 4, 5),
                new int[]{1, 2, 3, 4, 5},
                true,
                "ordinary acyclic list"
            )
        );

        tests.add(
            new TestCase(
                "A2",
                buildList(42),
                new int[]{42},
                true,
                "single-node acyclic list"
            )
        );

        tests.add(
            new TestCase(
                "C1",
                createCycle(
                    new int[]{1, 2, 3, 4, 5},
                    0
                ),
                new int[]{1, 2, 3, 4, 5},
                true,
                "cycle begins at head"
            )
        );

        tests.add(
            new TestCase(
                "C2",
                createCycle(
                    new int[]{1, 2, 3, 4, 5},
                    2
                ),
                new int[]{1, 2, 3, 4, 5},
                true,
                "cycle begins at middle node"
            )
        );

        tests.add(
            new TestCase(
                "C3",
                createCycle(
                    new int[]{1, 2, 3, 4, 5},
                    4
                ),
                new int[]{1, 2, 3, 4, 5},
                true,
                "tail points to itself"
            )
        );

        tests.add(
            new TestCase(
                "C4",
                createSelfLoop(99),
                new int[]{99},
                true,
                "single-node self-loop"
            )
        );

        tests.add(
            new TestCase(
                "D1",
                buildList(7, 7, 7, 7),
                new int[]{7, 7, 7, 7},
                true,
                "duplicate values without a cycle"
            )
        );

        tests.add(
            new TestCase(
                "D2",
                createCycle(
                    new int[]{7, 7, 7, 7},
                    1
                ),
                new int[]{7, 7, 7, 7},
                true,
                "duplicate values with a cycle"
            )
        );

        tests.add(
            new TestCase(
                "E1",
                null,
                new int[]{},
                false,
                "null head"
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
            "################ REMOVE LOOP LINKED LIST ###################"
        );

        System.out.println(
            "############################################################"
        );

        System.out.println();

        List<MethodCase> methods =
            List.of(
                new MethodCase(
                    "HashSet",
                    RemoveLoopLinkedList
                        ::removeLoopLinkedListHashing
                ),
                new MethodCase(
                    "Floyd’s Algorithm",
                    RemoveLoopLinkedList
                        ::removeLoopLinkedListFloydAlgo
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
