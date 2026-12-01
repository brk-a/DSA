import java.util.ArrayList;
import java.util.Arrays;
import java.util.HashMap;
import java.util.List;
import java.util.Map;

public class LRUCacheLinkedList {

    /* **********************************************************************
     * Node
     * **********************************************************************/

    static class Node {
        int key;
        int value;
        Node prev;
        Node next;

        Node(int key, int value) {
            this.key = key;
            this.value = value;
        }
    }

    /* **********************************************************************
     * Result
     * **********************************************************************/

    static record Result(
        int value,
        boolean valid
    ) {}

    static record Operation(
        int key,
        int value,
        boolean valid
    ) {}

    /* **********************************************************************
     * Doubly linked list
     * **********************************************************************/

    static class DoublyLinkedList {
        Node head;
        Node tail;

        DoublyLinkedList() {
            head = new Node(-1, -1);
            tail = new Node(-1, -1);

            head.next = tail;
            tail.prev = head;
        }

        Node addFirst(Node node) {
            node.next = head.next;
            node.prev = head;

            head.next.prev = node;
            head.next = node;

            return node;
        }

        void remove(Node node) {
            node.prev.next = node.next;
            node.next.prev = node.prev;

            node.prev = null;
            node.next = null;
        }

        Node removeLast() {
            if (tail.prev == head) {
                return null;
            }

            Node last = tail.prev;
            remove(last);

            return last;
        }

        void moveToFront(Node node) {
            remove(node);
            addFirst(node);
        }

        int size() {
            int size = 0;
            Node current = head.next;

            while (current != tail) {
                size++;
                current = current.next;
            }

            return size;
        }

        ArrayList<Integer> keysFromMostRecent() {
            ArrayList<Integer> keys =
                new ArrayList<>();

            Node current = head.next;

            while (current != tail) {
                keys.add(current.key);
                current = current.next;
            }

            return keys;
        }
    }

    /* **********************************************************************
     * LRU cache: HashMap + doubly linked list
     * **********************************************************************/

    static class LRUCache {
        private final int capacity;
        private final Map<Integer, Node> map;
        private final DoublyLinkedList list;

        LRUCache(int capacity) {
            if (capacity <= 0) {
                throw new IllegalArgumentException(
                    "Capacity must be positive"
                );
            }

            this.capacity = capacity;
            this.map = new HashMap<>();
            this.list = new DoublyLinkedList();
        }

        Result get(int key) {
            Node node = map.get(key);

            if (node == null) {
                return new Result(-1, false);
            }

            list.moveToFront(node);

            return new Result(node.value, true);
        }

        Operation put(int key, int value) {
            Node node = map.get(key);

            if (node != null) {
                node.value = value;
                list.moveToFront(node);

                return new Operation(
                    key,
                    value,
                    true
                );
            }

            if (map.size() == capacity) {
                Node leastRecentlyUsed =
                    list.removeLast();

                map.remove(
                    leastRecentlyUsed.key
                );
            }

            Node newNode =
                new Node(key, value);

            list.addFirst(newNode);
            map.put(key, newNode);

            return new Operation(
                key,
                value,
                true
            );
        }

        int size() {
            return map.size();
        }

        ArrayList<Integer> keysFromMostRecent() {
            return list.keysFromMostRecent();
        }
    }

    /* **********************************************************************
     * Array-backed LRU cache
     * **********************************************************************/

    static class ArrayLRUCache {
        private final int capacity;
        private final int[] keys;
        private final int[] values;
        private final long[] lastUsed;
        private int size;
        private long clock;

        ArrayLRUCache(int capacity) {
            if (capacity <= 0) {
                throw new IllegalArgumentException(
                    "Capacity must be positive"
                );
            }

            this.capacity = capacity;
            this.keys = new int[capacity];
            this.values = new int[capacity];
            this.lastUsed = new long[capacity];
            this.size = 0;
            this.clock = 0;
        }

        Result get(int key) {
            for (int i = 0; i < size; i++) {
                if (keys[i] == key) {
                    lastUsed[i] = ++clock;

                    return new Result(
                        values[i],
                        true
                    );
                }
            }

            return new Result(-1, false);
        }

        Operation put(int key, int value) {
            for (int i = 0; i < size; i++) {
                if (keys[i] == key) {
                    values[i] = value;
                    lastUsed[i] = ++clock;

                    return new Operation(
                        key,
                        value,
                        true
                    );
                }
            }

            if (size == capacity) {
                int leastRecentlyUsedIndex = 0;

                for (int i = 1; i < size; i++) {
                    if (
                        lastUsed[i]
                        < lastUsed[
                            leastRecentlyUsedIndex
                        ]
                    ) {
                        leastRecentlyUsedIndex = i;
                    }
                }

                keys[leastRecentlyUsedIndex] = key;
                values[leastRecentlyUsedIndex] = value;
                lastUsed[leastRecentlyUsedIndex] = ++clock;

                return new Operation(
                    key,
                    value,
                    true
                );
            }

            keys[size] = key;
            values[size] = value;
            lastUsed[size] = ++clock;
            size++;

            return new Operation(
                key,
                value,
                true
            );
        }

        int size() {
            return size;
        }

        ArrayList<Integer> keysFromMostRecent() {
            Integer[] indices =
                new Integer[size];

            for (int i = 0; i < size; i++) {
                indices[i] = i;
            }

            Arrays.sort(
                indices,
                (first, second) ->
                    Long.compare(
                        lastUsed[second],
                        lastUsed[first]
                    )
            );

            ArrayList<Integer> keysInOrder =
                new ArrayList<>();

            for (int index : indices) {
                keysInOrder.add(keys[index]);
            }

            return keysInOrder;
        }
    }

    /* **********************************************************************
     * Singly linked list LRU cache
     * **********************************************************************/

    static class SinglyLinkedLRUCache {
        private final int capacity;
        private final Map<Integer, Node> map;
        private Node head;
        private Node tail;

        SinglyLinkedLRUCache(int capacity) {
            if (capacity <= 0) {
                throw new IllegalArgumentException(
                    "Capacity must be positive"
                );
            }

            this.capacity = capacity;
            this.map = new HashMap<>();
            this.head = null;
            this.tail = null;
        }

        Result get(int key) {
            Node node = map.get(key);

            if (node == null) {
                return new Result(-1, false);
            }

            moveToFront(node);

            return new Result(node.value, true);
        }

        Operation put(int key, int value) {
            Node node = map.get(key);

            if (node != null) {
                node.value = value;
                moveToFront(node);

                return new Operation(
                    key,
                    value,
                    true
                );
            }

            if (map.size() == capacity) {
                removeLeastRecentlyUsed();
            }

            Node newNode =
                new Node(key, value);

            addFirst(newNode);
            map.put(key, newNode);

            return new Operation(
                key,
                value,
                true
            );
        }

        private void addFirst(Node node) {
            if (head == null) {
                head = node;
                tail = node;
                return;
            }

            node.next = head;
            head = node;
        }

        private void remove(Node node) {
            if (head == node) {
                head = node.next;

                if (head == null) {
                    tail = null;
                }

                return;
            }

            Node previous = head;

            while (previous.next != node) {
                previous = previous.next;
            }

            previous.next = node.next;

            if (tail == node) {
                tail = previous;
            }
        }

        private void moveToFront(Node node) {
            if (head == node) {
                return;
            }

            remove(node);
            addFirst(node);
        }

        private void removeLeastRecentlyUsed() {
            if (tail == null) {
                return;
            }

            Node leastRecentlyUsed = tail;

            map.remove(leastRecentlyUsed.key);
            remove(leastRecentlyUsed);
        }

        int size() {
            return map.size();
        }

        ArrayList<Integer> keysFromMostRecent() {
            ArrayList<Integer> keys =
                new ArrayList<>();

            Node current = head;

            while (current != null) {
                keys.add(current.key);
                current = current.next;
            }

            return keys;
        }
    }

    /* **********************************************************************
     * Test Harness
     * **********************************************************************/

    static class CacheOperation {
        final String operation;
        final int key;
        final int value;
        final Integer expected;
        final boolean expectedValid;

        CacheOperation(
            String operation,
            int key,
            int value,
            Integer expected,
            boolean expectedValid
        ) {
            this.operation = operation;
            this.key = key;
            this.value = value;
            this.expected = expected;
            this.expectedValid = expectedValid;
        }
    }

    @FunctionalInterface
    interface CacheAlgorithm {
        Object create(int capacity);
    }

    static class CacheMethodCase {
        final String name;
        final CacheAlgorithm creator;

        CacheMethodCase(
            String name,
            CacheAlgorithm creator
        ) {
            this.name = name;
            this.creator = creator;
        }
    }

    static void runTests(
        CacheMethodCase method,
        List<CacheOperation> operations,
        List<Integer> expectedFinalOrder
    ) {
        printSeparator();
        System.out.println(method.name);
        printSeparator();

        Object cache =
            method.creator.create(2);

        int passed = 0;
        int failed = 0;

        for (CacheOperation operation : operations) {
            try {
                Integer actual = null;
                boolean actualValid = false;

                if (
                    operation.operation
                        .equals("get")
                ) {
                    if (cache instanceof LRUCache lru) {
                        Result result =
                            lru.get(operation.key);

                        actual = result.value();
                        actualValid = result.valid();
                    } else if (
                        cache instanceof ArrayLRUCache array
                    ) {
                        Result result =
                            array.get(operation.key);

                        actual = result.value();
                        actualValid = result.valid();
                    } else if (
                        cache instanceof
                            SinglyLinkedLRUCache singly
                    ) {
                        Result result =
                            singly.get(operation.key);

                        actual = result.value();
                        actualValid = result.valid();
                    }
                } else if (
                    operation.operation
                        .equals("put")
                ) {
                    if (cache instanceof LRUCache lru) {
                        Operation result =
                            lru.put(
                                operation.key,
                                operation.value
                            );

                        actual = result.value();
                        actualValid = result.valid();
                    } else if (
                        cache instanceof ArrayLRUCache array
                    ) {
                        Operation result =
                            array.put(
                                operation.key,
                                operation.value
                            );

                        actual = result.value();
                        actualValid = result.valid();
                    } else if (
                        cache instanceof
                            SinglyLinkedLRUCache singly
                    ) {
                        Operation result =
                            singly.put(
                                operation.key,
                                operation.value
                            );

                        actual = result.value();
                        actualValid = result.valid();
                    }
                }

                boolean success =
                    actualValid
                        == operation.expectedValid
                    && actual
                        == operation.expected;

                if (success) {
                    passed++;

                    System.out.printf(
                        "PASS %s(%d)%n",
                        operation.operation,
                        operation.key
                    );
                } else {
                    failed++;

                    System.out.printf(
                        "FAIL %s(%d)%n",
                        operation.operation,
                        operation.key
                    );

                    System.out.println(
                        "  expected = "
                            + operation.expected
                            + ", valid = "
                            + operation.expectedValid
                    );

                    System.out.println(
                        "  actual   = "
                            + actual
                            + ", valid = "
                            + actualValid
                    );
                }
            } catch (Exception ex) {
                failed++;

                System.out.printf(
                    "FAIL %s(%d)%n",
                    operation.operation,
                    operation.key
                );

                System.out.println(
                    "  exception = "
                        + ex
                );
            }
        }

        ArrayList<Integer> actualFinalOrder;

        if (cache instanceof LRUCache lru) {
            actualFinalOrder =
                lru.keysFromMostRecent();
        } else if (
            cache instanceof ArrayLRUCache array
        ) {
            actualFinalOrder =
                array.keysFromMostRecent();
        } else {
            SinglyLinkedLRUCache singly =
                (SinglyLinkedLRUCache) cache;

            actualFinalOrder =
                singly.keysFromMostRecent();
        }

        if (
            actualFinalOrder.equals(
                expectedFinalOrder
            )
        ) {
            passed++;

            System.out.println(
                "PASS final access order"
            );
        } else {
            failed++;

            System.out.println(
                "FAIL final access order"
            );

            System.out.println(
                "  expected = "
                    + expectedFinalOrder
            );

            System.out.println(
                "  actual   = "
                    + actualFinalOrder
            );
        }

        printResults(
            passed,
            failed,
            passed + failed
        );
    }

    static List<CacheOperation> buildOperations() {
        return List.of(
            new CacheOperation(
                "put",
                1,
                1,
                1,
                true
            ),
            new CacheOperation(
                "put",
                2,
                2,
                2,
                true
            ),
            new CacheOperation(
                "get",
                1,
                0,
                1,
                true
            ),
            new CacheOperation(
                "put",
                3,
                3,
                3,
                true
            ),
            new CacheOperation(
                "get",
                2,
                0,
                -1,
                false
            ),
            new CacheOperation(
                "put",
                4,
                4,
                4,
                true
            ),
            new CacheOperation(
                "get",
                1,
                0,
                -1,
                false
            ),
            new CacheOperation(
                "get",
                3,
                0,
                3,
                true
            ),
            new CacheOperation(
                "get",
                4,
                0,
                4,
                true
            )
        );
    }

    static List<Integer> expectedFinalOrder() {
        return List.of(4, 3, 1);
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
            "################## LRU CACHE LINKED LIST ###################"
        );

        System.out.println(
            "############################################################"
        );

        System.out.println();

        List<CacheMethodCase> methods =
            List.of(
                new CacheMethodCase(
                    "Array with Timestamps",
                    ArrayLRUCache::new
                ),
                new CacheMethodCase(
                    "Singly Linked List",
                    SinglyLinkedLRUCache::new
                ),
                new CacheMethodCase(
                    "HashMap + Doubly Linked List",
                    LRUCache::new
                )
            );

        List<CacheOperation> operations =
            buildOperations();

        List<Integer> expectedOrder =
            expectedFinalOrder();

        for (CacheMethodCase method : methods) {
            runTests(
                method,
                operations,
                expectedOrder
            );
        }
    }
}