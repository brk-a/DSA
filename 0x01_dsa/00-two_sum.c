#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

bool twoSumBruteForce(
    const int *array,
    int n,
    int target
) {
    if (
        array == NULL
        || n <= 0
    ) {
        return false;
    }

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (array[i] + array[j] == target) {
                return true;
            }
        }
    }

    return false;
}

bool twoSumHashing(
    const int *array,
    int n,
    int target
) {
    if (
        array == NULL
        || n <= 0
    ) {
        return false;
    }

    int capacity = 2 * n;

    int *keys =
        malloc(
            (size_t) capacity
            * sizeof(int)
        );

    bool *used =
        malloc(
            (size_t) capacity
            * sizeof(bool)
        );

    if (
        keys == NULL
        || used == NULL
    ) {
        free(keys);
        free(used);

        return false;
    }

    memset(
        used,
        false,
        (size_t) capacity
        * sizeof(bool)
    );

    for (int i = 0; i < n; i++) {
        int complement =
            target - array[i];

        int index =
            ((complement % capacity) + capacity)
            % capacity;

        while (used[index]) {
            if (keys[index] == complement) {
                free(keys);
                free(used);

                return true;
            }

            index = (index + 1) % capacity;
        }

        index =
            ((array[i] % capacity) + capacity)
            % capacity;

        while (used[index]) {
            if (keys[index] == array[i]) {
                break;
            }

            index = (index + 1) % capacity;
        }

        if (!used[index]) {
            keys[index] = array[i];
            used[index] = true;
        }
    }

    free(keys);
    free(used);

    return false;
}

typedef struct TestCase {
    const char *id;
    const int *array;
    int n;
    int target;
    bool expected;
    const char *description;
} TestCase;

typedef bool (*TwoSumAlgorithm)(
    const int *array,
    int n,
    int target
);

typedef struct MethodCase {
    const char *name;
    TwoSumAlgorithm algorithm;
} MethodCase;

static void printSeparator(void) {
    printf(
        "============================================================\n"
    );
}

static void printResults(
    int passed,
    int failed,
    int total
) {
    printf(
        "\nResults: %d passed, %d failed, %d total\n\n",
        passed,
        failed,
        total
    );
}

static void runTests(
    const MethodCase *method,
    const TestCase *tests,
    int testCount
) {
    printSeparator();
    printf("%s\n", method->name);
    printSeparator();

    int passed = 0;
    int failed = 0;

    for (int i = 0; i < testCount; i++) {
        bool actual =
            method->algorithm(
                tests[i].array,
                tests[i].n,
                tests[i].target
            );

        if (actual == tests[i].expected) {
            passed++;

            printf(
                "PASS %s (%s)\n",
                tests[i].id,
                tests[i].description
            );

            printf(
                "  target = %d, result = %s\n",
                tests[i].target,
                actual ? "true" : "false"
            );
        } else {
            failed++;

            printf(
                "FAIL %s (%s)\n",
                tests[i].id,
                tests[i].description
            );

            printf(
                "  expected = %s\n",
                tests[i].expected
                    ? "true"
                    : "false"
            );

            printf(
                "  actual   = %s\n",
                actual ? "true" : "false"
            );
        }
    }

    printResults(
        passed,
        failed,
        testCount
    );
}

static void runRandomisedTests(
    const MethodCase *methods,
    int methodCount,
    int iterations
) {
    printSeparator();
    printf("Randomised Cross Checks\n");
    printSeparator();

    unsigned int seed = 20261205U;

    for (int iteration = 1; iteration <= iterations; iteration++) {
        seed = seed * 1103515245U + 12345U;
        int n = (int) (seed % 50U) + 1;

        seed = seed * 1103515245U + 12345U;
        int target = (int) (seed % 2001U) - 1000;

        int *values =
            malloc(
                (size_t) n
                * sizeof(int)
            );

        if (values == NULL) {
            printf(
                "Memory allocation failed\n"
            );

            return;
        }

        for (int i = 0; i < n; i++) {
            seed = seed * 1103515245U + 12345U;
            values[i] = (int) (seed % 2001U) - 1000;
        }

        bool expected =
            twoSumBruteForce(
                values,
                n,
                target
            );

        for (int m = 0; m < methodCount; m++) {
            bool actual =
                methods[m].algorithm(
                    values,
                    n,
                    target
                );

            if (actual != expected) {
                printf(
                    "Randomised test FAILED\n"
                );

                printf(
                    "iteration = %d\n",
                    iteration
                );

                printf(
                    "algorithm = %s\n",
                    methods[m].name
                );

                printf(
                    "target = %d\n",
                    target
                );

                printf(
                    "array = ["
                );

                for (int i = 0; i < n; i++) {
                    printf(
                        "%d%s",
                        values[i],
                        i + 1 < n ? ", " : ""
                    );
                }

                printf("]\n");

                printf(
                    "expected = %s\n",
                    expected ? "true" : "false"
                );

                printf(
                    "actual = %s\n",
                    actual ? "true" : "false"
                );

                free(values);
                return;
            }
        }

        free(values);
    }

    printf(
        "All %d randomised tests passed.\n\n",
        iterations
    );
}

int main(void) {
    printf(
        "############################################################\n"
    );

    printf(
        "######################### TWO SUM ##########################\n"
    );

    printf(
        "############################################################\n\n"
    );

    static const int positive[] = {2, 7, 11, 15};
    static const int negative[] = {-3, 4, 3, 90};
    static const int duplicates[] = {3, 3};
    static const int zero[] = {0, 4, 3, 0};
    static const int noPair[] = {1, 2, 4};
    static const int single[] = {5};

    static const TestCase tests[] = {
        {
            "A1",
            positive,
            4,
            9,
            true,
            "2 + 7 = 9"
        },
        {
            "A2",
            positive,
            4,
            26,
            true,
            "11 + 15 = 26"
        },
        {
            "A3",
            positive,
            4,
            30,
            false,
            "no pair sums to 30"
        },
        {
            "A4",
            negative,
            4,
            0,
            true,
            "-3 + 3 = 0"
        },
        {
            "A5",
            negative,
            4,
            1,
            true,
            "4 + -3 = 1"
        },
        {
            "A6",
            duplicates,
            2,
            6,
            true,
            "duplicate values may form a pair"
        },
        {
            "A7",
            duplicates,
            2,
            3,
            false,
            "cannot use the same element twice"
        },
        {
            "A8",
            zero,
            4,
            0,
            true,
            "0 + 0 = 0"
        },
        {
            "A9",
            noPair,
            3,
            8,
            false,
            "no valid pair"
        },
        {
            "A10",
            single,
            1,
            10,
            false,
            "one element cannot form a pair"
        },
        {
            "A11",
            NULL,
            0,
            10,
            false,
            "null array"
        },
        {
            "A12",
            positive,
            -1,
            9,
            false,
            "negative length"
        }
    };

    static const MethodCase methods[] = {
        {
            "Brute Force",
            twoSumBruteForce
        },
        {
            "Hashing",
            twoSumHashing
        }
    };

    int methodCount =
        (int) (
            sizeof(methods)
            / sizeof(methods[0])
        );

    int testCount =
        (int) (
            sizeof(tests)
            / sizeof(tests[0])
        );

    for (int i = 0; i < methodCount; i++) {
        runTests(
            &methods[i],
            tests,
            testCount
        );
    }

    runRandomisedTests(
        methods,
        methodCount,
        5000
    );

    return 0;
}
