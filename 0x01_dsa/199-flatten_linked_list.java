import java.util.ArrayList;
import java.util.Arrays;
import java.util.Collections;
import java.util.List;
import java.util.PriorityQueue;
import java.util.Random;
import java.util.function.Function;

public class FlattenLinkedList {

    /* **********************************************************************
     * Node
     * **********************************************************************/

    static class Node {
        int val;
        Node bottom;
        Node next;

        Node(int val) {
            this.val = val;
            this.bottom = null;
            this.next = null;
        }

        Node(int val, Node bottom, Node next) {
            this.val = val;
            this.bottom = bottom;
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

    static Node node(
        int val,
        Node bottom,
        Node next
    ) {
        return new Node(val, bottom, next);
    }

    /**
     * Recursively flattens the next chain, then merges
     * the current bottom-linked list with the flattened result.
     *
     * Time: O(N * L)
     * Space: O(L) recursion stack
     *
     * N = total nodes
     * L = number of next-level lists
     */
    static Result flattenLinkedListRecurseMerge(Node head) {
        if (!validNode(head)) {
            return new Result(null, false);
        }

        Node flattened =
            flattenRecurseMerge(head);

        return new Result(flattened, true);
    }

    static Node flattenRecurseMerge(Node head) {
        if (head == null) {
            return null;
        }

        Node nextFlattened =
            flattenRecurseMerge(head.next);

        head.next = null;

        return merge(
            head,
            nextFlattened
        );
    }

    /**
     * Collects all nodes, sorts them by value,
     * and rebuilds one bottom-linked list.
     *
     * Time: O(N log N)
     * Space: O(N)
     */
    static Result flattenLinkedListSorting(Node head) {
        if (!validNode(head)) {
            return new Result(null, false);
        }

        ArrayList<Node> nodes =
            new ArrayList<>();

        collectNodes(head, nodes);

        nodes.sort(
            (first, second) ->
                Integer.compare(
                    first.val,
                    second.val
                )
        );

        for (int i = 0; i < nodes.size(); i++) {
            nodes.get(i).next = null;

            nodes.get(i).bottom =
                i + 1 < nodes.size()
                    ? nodes.get(i + 1)
                    : null;
        }

        Node flattenedHead =
            nodes.isEmpty()
                ? null
                : nodes.get(0);

        return new Result(flattenedHead, true);
    }

    static void collectNodes(
        Node head,
        ArrayList<Node> nodes
    ) {
        Node current = head;

        while (current != null) {
            Node bottom = current.bottom;

            nodes.add(current);

            current.next = null;
            current.bottom = null;

            current = bottom;
        }
    }

    /**
     * Min-heap k-way merge.
     *
     * Time: O(N log L)
     * Space: O(L)
     */
    static Result flattenLinkedListMinHeap(Node head) {
        if (!validNode(head)) {
            return new Result(null, false);
        }

        PriorityQueue<Node> priorityQueue =
            new PriorityQueue<>(
                (first, second) ->
                    Integer.compare(
                        first.val,
                        second.val
                    )
            );

        Node current = head;

        while (current != null) {
            Node bottom = current.bottom;

            current.next = null;
            current.bottom = null;

            if (bottom != null) {
                priorityQueue.offer(bottom);
            }

            current = bottom;
        }

        /*
         * The original head nodes were detached above,
         * so add them explicitly.
         */
        current = head;

        while (current != null) {
            priorityQueue.offer(current);
            current = current.next;
        }

        Node dummy = node(0);
        Node tail = dummy;

        while (!priorityQueue.isEmpty()) {
            Node smallest = priorityQueue.poll();

            tail.bottom = smallest;
            tail = smallest;

            if (smallest.bottom != null) {
                priorityQueue.offer(smallest.bottom);
                smallest.bottom = null;
            }
        }

        return new Result(dummy.bottom, true);
    }

    /**
     * Merges two sorted bottom-linked lists.
     *
     * The result uses bottom pointers only.
     */
    static Node merge(
        Node first,
        Node second
    ) {
        Node dummy = node(0);
        Node tail = dummy;

        while (
            first != null
            && second != null
        ) {
            if (first.val <= second.val) {
                tail.bottom = first;
                first = first.bottom;
            } else {
                tail.bottom = second;
                second = second.bottom;
            }

            tail = tail.bottom;
        }

        tail.bottom =
            first != null
                ? first
                : second;

        Node result = dummy.bottom;

        clearNextPointers(result);

        return result;
    }

    static void clearNextPointers(Node head) {
        Node current = head;

        while (current != null) {
            Node bottom = current.bottom;

            current.next = null;
            current = bottom;
        }
    }

    /* **********************************************************************
     * List Helpers
     * **********************************************************************/

    static Node buildBottomList(int... values) {
        Node head = null;
        Node tail = null;

        for (int value : values) {
            Node current = node(value);

            if (head == null) {
                head = current;
                tail = current;
            } else {
                tail.bottom = current;
                tail = current;
            }
        }

        return head;
    }

    static Node buildMultilevelList(int[][] lists) {
        Node head = null;
        Node tail = null;

        for (int[] values : lists) {
            Node current =
                buildBottomList(values);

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

    static ArrayList<Integer> toBottomValues(Node head) {
        ArrayList<Integer> values =
            new ArrayList<>();

        Node current = head;

        while (current != null) {
            values.add(current.val);
            current = current.bottom;
        }

        return values;
    }

    static boolean nextPointersAreNull(Node head) {
        Node current = head;

        while (current != null) {
            if (current.next != null) {
                return false;
            }

            current = current.bottom;
        }

        return true;
    }

    static boolean isSorted(ArrayList<Integer> values) {
        for (int i = 1; i < values.size(); i++) {
            if (
                values.get(i - 1)
                > values.get(i)
            ) {
                return false;
            }
        }

        return true;
    }

    static int countNodes(Node head) {
        int count = 0;
        Node current = head;

        while (current != null) {
            count++;
            current = current.bottom;
        }

        return count;
    }

    /* **********************************************************************
     * Test Harness
     * **********************************************************************/

    static class TestCase {
        final String id;
        final int[][] lists;
        final int[] expected;
        final boolean expectedValid;
        final String description;

        TestCase(
            String id,
            int[][] lists,
            int[] expected,
            boolean expectedValid,
            String description
        ) {
            this.id = id;
            this.lists = lists;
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
            Node head =
                buildMultilevelList(test.lists);

            try {
                Result actual =
                    method.algorithm.solve(head);

                boolean success =
                    actual.valid()
                        == test.expectedValid
                    && toBottomValues(actual.head()).equals(
                        toIntegerList(test.expected)
                    )
                    && nextPointersAreNull(actual.head())
                    && isSorted(
                        toBottomValues(actual.head())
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
                            + toBottomValues(actual.head())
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
                            + Arrays.toString(test.expected)
                            + ", valid = "
                            + test.expectedValid
                    );

                    System.out.println(
                        "  actual   = "
                            + toBottomValues(actual.head())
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
                Node head =
                    buildMultilevelList(test.lists);

                Result result =
                    method.algorithm.solve(head);

                ArrayList<Integer> values =
                    toBottomValues(result.head());

                results.add(values);

                if (
                    result.valid()
                        != test.expectedValid
                    || !values.equals(
                        toIntegerList(test.expected)
                    )
                    || !nextPointersAreNull(result.head())
                    || !isSorted(values)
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
            new Random(20261203L);

        for (
            int iteration = 1;
            iteration <= iterations;
            iteration++
        ) {
            int listCount =
                random.nextInt(8) + 1;

            int[][] lists =
                new int[listCount][];

            ArrayList<Integer> expected =
                new ArrayList<>();

            for (int i = 0; i < listCount; i++) {
                int size =
                    random.nextInt(10);

                int[] values =
                    randomSortedList(random, size);

                lists[i] = values;

                expected.addAll(
                    toIntegerList(values)
                );
            }

            expected.sort(null);

            for (MethodCase method : methods) {
                Node head =
                    buildMultilevelList(lists);

                Result result =
                    method.algorithm.solve(head);

                boolean success =
                    result.valid()
                    && toBottomValues(result.head()).equals(
                        expected
                    )
                    && nextPointersAreNull(result.head())
                    && isSorted(
                        toBottomValues(result.head())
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
                        "lists = "
                            + Arrays.deepToString(lists)
                    );

                    System.out.println(
                        "expected = "
                            + expected
                    );

                    System.out.println(
                        "actual = "
                            + toBottomValues(result.head())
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

    static int[] randomSortedList(
        Random random,
        int size
    ) {
        int[] values =
            new int[size];

        for (int i = 0; i < size; i++) {
            values[i] =
                random.nextInt(201) - 100;
        }

        Arrays.sort(values);
        return values;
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
                new int[][]{
                    {5, 7, 8, 30},
                    {10, 20},
                    {19, 22, 50},
                    {28, 35, 40, 45}
                },
                new int[]{
                    5, 7, 8, 10,
                    19, 20, 22, 28,
                    30, 35, 40, 45, 50
                },
                true,
                "classic four-list flattening"
            )
        );

        tests.add(
            new TestCase(
                "A2",
                new int[][]{
                    {1, 3, 5},
                    {2, 4, 6}
                },
                new int[]{1, 2, 3, 4, 5, 6},
                true,
                "two interleaved lists"
            )
        );

        tests.add(
            new TestCase(
                "A3",
                new int[][]{
                    {1, 2, 3}
                },
                new int[]{1, 2, 3},
                true,
                "single bottom list"
            )
        );

        tests.add(
            new TestCase(
                "A4",
                new int[][]{
                    {},
                    {1, 2, 3}
                },
                new int[]{1, 2, 3},
                true,
                "one empty list"
            )
        );

        tests.add(
            new TestCase(
                "A5",
                new int[][]{
                    {},
                    {},
                    {}
                },
                new int[]{},
                true,
                "all lists empty"
            )
        );

        tests.add(
            new TestCase(
                "D1",
                new int[][]{
                    {7, 7, 7},
                    {7, 7}
                },
                new int[]{7, 7, 7, 7, 7},
                true,
                "duplicate values"
            )
        );

        tests.add(
            new TestCase(
                "D2",
                new int[][]{
                    {-10, -5},
                    {-7},
                    {0, 3}
                },
                new int[]{-10, -7, -5, 0, 3},
                true,
                "negative and positive values"
            )
        );

        tests.add(
            new TestCase(
                "D3",
                new int[][]{
                    {4, 5, 6},
                    {1, 2, 3}
                },
                new int[]{1, 2, 3, 4, 5, 6},
                true,
                "second list precedes first"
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
            "##################### FLATTEN LINKED LIST ##################"
        );

        System.out.println(
            "############################################################"
        );

        System.out.println();

        List<MethodCase> methods =
            List.of(
                new MethodCase(
                    "Recursive Merge",
                    FlattenLinkedList
                        ::flattenLinkedListRecurseMerge
                ),
                new MethodCase(
                    "Collect and Sort",
                    FlattenLinkedList
                        ::flattenLinkedListSorting
                ),
                new MethodCase(
                    "Min Heap",
                    FlattenLinkedList
                        ::flattenLinkedListMinHeap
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
