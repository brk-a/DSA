import java.util.ArrayList;
import java.util.HashMap;
import java.util.List;
import java.util.Map;
import java.util.Random;

public class CloneWithPointersLinkedList {

    /* **********************************************************************
     * Node
     * **********************************************************************/

    static class Node {
        int val;
        Node rand;
        Node next;

        Node(int val) {
            this.val = val;
            this.rand = null;
            this.next = null;
        }

        Node(
            int val,
            Node rand,
            Node next
        ) {
            this.val = val;
            this.rand = rand;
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
        Node next
    ) {
        return new Node(val, null, next);
    }

    static Node node(
        int val,
        Node rand
    ) {
        return new Node(val, rand, null);
    }

    static Node node(
        int val,
        Node rand,
        Node next
    ) {
        return new Node(val, rand, next);
    }

    /**
     * Deep clones the list using a HashMap.
     *
     * Time: O(n)
     * Space: O(n)
     */
    static Result cloneWithPointersHashing(Node head) {
        if (!validNode(head)) {
            return new Result(null, false);
        }

        Map<Node, Node> map =
            new HashMap<>();

        Node current = head;

        while (current != null) {
            map.put(
                current,
                new Node(current.val)
            );

            current = current.next;
        }

        current = head;

        while (current != null) {
            Node clonedCurrent =
                map.get(current);

            clonedCurrent.next =
                map.get(current.next);

            clonedCurrent.rand =
                map.get(current.rand);

            current = current.next;
        }

        return new Result(
            map.get(head),
            true
        );
    }

    /**
     * Deep clones the list by interleaving clone nodes
     * immediately after their originals.
     *
     * Time: O(n)
     * Space: O(1)
     */
    static Result cloneWithPointersInsertNodesInPlace(Node head) {
        if (!validNode(head)) {
            return new Result(null, false);
        }

        /*
         * Pass 1: insert each clone after its original.
         *
         * original -> clone -> original.next
         */
        Node current = head;

        while (current != null) {
            Node clone =
                new Node(current.val);

            clone.next = current.next;
            current.next = clone;

            current = clone.next;
        }

        /*
         * Pass 2: assign random pointers.
         *
         * If original.rand points to R,
         * then clone.rand points to R.next,
         * which is R's clone.
         */
        current = head;

        while (current != null) {
            Node clone = current.next;

            if (current.rand != null) {
                clone.rand =
                    current.rand.next;
            }

            current = clone.next;
        }

        /*
         * Pass 3: separate original and cloned lists.
         */
        Node original = head;
        Node clonedHead = head.next;
        Node clone = clonedHead;

        while (
            original != null
            && clone != null
        ) {
            original.next =
                clone.next;

            clone.next =
                original.next != null
                    ? original.next.next
                    : null;

            original =
                original.next;

            clone =
                clone.next;
        }

        return new Result(
            clonedHead,
            true
        );
    }

    /* **********************************************************************
     * List Helpers
     * **********************************************************************/

    static Node buildList(
        int[] values,
        int[] randomIndices
    ) {
        if (
            values == null
            || values.length == 0
            || randomIndices == null
            || randomIndices.length
                != values.length
        ) {
            return null;
        }

        ArrayList<Node> nodes =
            new ArrayList<>();

        for (int value : values) {
            nodes.add(node(value));
        }

        for (int i = 0; i < nodes.size(); i++) {
            if (i + 1 < nodes.size()) {
                nodes.get(i).next =
                    nodes.get(i + 1);
            }

            int randomIndex =
                randomIndices[i];

            if (randomIndex != -1) {
                nodes.get(i).rand =
                    nodes.get(randomIndex);
            }
        }

        return nodes.get(0);
    }

    static ArrayList<Node> collectNodes(Node head) {
        ArrayList<Node> nodes =
            new ArrayList<>();

        Node current = head;

        while (current != null) {
            nodes.add(current);
            current = current.next;
        }

        return nodes;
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

    static ArrayList<Integer> toRandomIndices(Node head) {
        ArrayList<Node> nodes =
            collectNodes(head);

        Map<Node, Integer> indices =
            new HashMap<>();

        for (int i = 0; i < nodes.size(); i++) {
            indices.put(
                nodes.get(i),
                i
            );
        }

        ArrayList<Integer> randomIndices =
            new ArrayList<>();

        for (Node current : nodes) {
            if (current.rand == null) {
                randomIndices.add(-1);
            } else {
                randomIndices.add(
                    indices.get(current.rand)
                );
            }
        }

        return randomIndices;
    }

    static boolean isDeepClone(
        Node original,
        Node clone
    ) {
        if (
            original == null
            || clone == null
        ) {
            return false;
        }

        Map<Node, Node> originalToClone =
            new HashMap<>();

        Node originalCurrent = original;
        Node cloneCurrent = clone;

        while (
            originalCurrent != null
            && cloneCurrent != null
        ) {
            if (
                originalCurrent.val
                != cloneCurrent.val
            ) {
                return false;
            }

            if (
                originalCurrent
                == cloneCurrent
            ) {
                return false;
            }

            originalToClone.put(
                originalCurrent,
                cloneCurrent
            );

            originalCurrent =
                originalCurrent.next;

            cloneCurrent =
                cloneCurrent.next;
        }

        if (
            originalCurrent != null
            || cloneCurrent != null
        ) {
            return false;
        }

        originalCurrent = original;
        cloneCurrent = clone;

        while (originalCurrent != null) {
            Node expectedRandom =
                originalCurrent.rand == null
                    ? null
                    : originalToClone.get(
                        originalCurrent.rand
                    );

            if (
                cloneCurrent.rand
                != expectedRandom
            ) {
                return false;
            }

            originalCurrent =
                originalCurrent.next;

            cloneCurrent =
                cloneCurrent.next;
        }

        return true;
    }

    static boolean originalListRestored(
        Node original,
        int[] values,
        int[] randomIndices
    ) {
        if (
            original == null
            || values == null
            || randomIndices == null
            || values.length
                != randomIndices.length
        ) {
            return false;
        }

        ArrayList<Node> nodes =
            collectNodes(original);

        if!  (nodes.size() == values.length) {
            return false;
        }

        for (int i = 0; i < nodes.size(); i++) {
            if (
                nodes.get(i).val
                != values[i]
            ) {
                return false;
            }

            int expectedRandomIndex =
                randomIndices[i];

            Node expectedRandom =
                expectedRandomIndex == -1
                    ? null
                    : nodes.get(
                        expectedRandomIndex
                    );

            if (
                nodes.get(i).rand
                != expectedRandom
            ) {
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
        final int[] randomIndices;
        final String description;

        TestCase(
            String id,
            int[] values,
            int[] randomIndices,
            String description
        ) {
            this.id = id;
            this.values = values;
            this.randomIndices = randomIndices;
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
            Node original =
                buildList(
                    test.values,
                    test.randomIndices
                );

            try {
                Result actual =
                    method.algorithm.solve(original);

                boolean success =
                    actual.valid()
                    && isDeepClone(
                        original,
                        actual.head()
                    );

                if (
                    method.name.contains(
                        "In Place"
                    )
                ) {
                    success =
                        success
                        && originalListRestored(
                            original,
                            test.values,
                            test.randomIndices
                        );
                }

                if (success) {
                    passed++;

                    System.out.printf(
                        "PASS %s (%s)%n",
                        test.id,
                        test.description
                    );

                    System.out.println(
                        "  clone values = "
                            + toValues(actual.head())
                    );

                    System.out.println(
                        "  clone random indices = "
                            + toRandomIndices(actual.head())
                    );
                } else {
                    failed++;

                    System.out.printf(
                        "FAIL %s (%s)%n",
                        test.id,
                        test.description
                    );

                    System.out.println(
                        "  clone values = "
                            + toValues(actual.head())
                    );

                    System.out.println(
                        "  clone random indices = "
                            + toRandomIndices(actual.head())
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

            Node original =
                buildList(
                    test.values,
                    test.randomIndices
                );

            for (MethodCase method : methods) {
                Result result =
                    method.algorithm.solve(original);

                ArrayList<Integer> values =
                    toValues(result.head());

                results.add(values);

                if (
                    !result.valid()
                    || !isDeepClone(
                        original,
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
            new Random(20261204L);

        for (
            int iteration = 1;
            iteration <= iterations;
            iteration++
        ) {
            int size =
                random.nextInt(20) + 1;

            int[] values =
                new int[size];

            int[] randomIndices =
                new int[size];

            for (int i = 0; i < size; i++) {
                values[i] =
                    random.nextInt(201) - 100;

                randomIndices[i] =
                    random.nextInt(size + 1) - 1;
            }

            Node original =
                buildList(
                    values,
                    randomIndices
                );

            for (MethodCase method : methods) {
                Result result =
                    method.algorithm.solve(original);

                boolean success =
                    result.valid()
                    && isDeepClone(
                        original,
                        result.head()
                    );

                if (
                    method.name.contains(
                        "In Place"
                    )
                ) {
                    success =
                        success
                        && originalListRestored(
                            original,
                            values,
                            randomIndices
                        );
                }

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
                        "values = "
                            + Arrays.toString(values)
                    );

                    System.out.println(
                        "random indices = "
                            + Arrays.toString(randomIndices)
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

    /* **********************************************************************
     * Test Data
     * **********************************************************************/

    static List<TestCase> buildTests() {
        List<TestCase> tests =
            new ArrayList<>();

        tests.add(
            new TestCase(
                "A1",
                new int[]{7, 13, 11, 10, 1},
                new int[]{-1, 0, 4, 2, 0},
                "LeetCode-style random pointers"
            )
        );

        tests.add(
            new TestCase(
                "A2",
                new int[]{1, 2},
                new int[]{1, 0},
                "mutual random pointers"
            )
        );

        tests.add(
            new TestCase(
                "A3",
                new int[]{3, 7, 8, 10},
                new int[]{0, -1, 3, 2},
                "self random pointer"
            )
        );

        tests.add(
            new TestCase(
                "A4",
                new int[]{5},
                new int[]{0},
                "single-node self-loop"
            )
        );

        tests.add(
            new TestCase(
                "A5",
                new int[]{5},
                new int[]{-1},
                "single-node null random"
            )
        );

        tests.add(
            new TestCase(
                "A6",
                new int[]{1, 2, 3, 4},
                new int[]{-1, -1, -1, -1},
                "all random pointers null"
            )
        );

        tests.add(
            new TestCase(
                "A7",
                new int[]{1, 2, 3, 4},
                new int[]{3, 2, 1, 0},
                "reverse random pointers"
            )
        );

        tests.add(
            new TestCase(
                "A8",
                new int[]{-10, -5, 0, 5, 10},
                new int[]{4, 0, 2, 1, 3},
                "negative and positive values"
            )
        );

        tests.add(
            new TestCase(
                "E1",
                null,
                new int[]{},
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
            "############ CLONE WITH POINTERS LINKED LIST ###############"
        );

        System.out.println(
            "############################################################"
        );

        System.out.println();

        List<MethodCase> methods =
            List.of(
                new MethodCase(
                    "HashMap",
                    CloneWithPointersLinkedList
                        ::cloneWithPointersHashing
                ),
                new MethodCase(
                    "In Place",
                    CloneWithPointersLinkedList
                        ::cloneWithPointersInsertNodesInPlace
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
