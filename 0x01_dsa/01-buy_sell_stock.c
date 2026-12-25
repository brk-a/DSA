#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

/* **********************************************************************
 * Result
 * **********************************************************************/

typedef struct Result {
    int value;
    bool valid;
} Result;

/* **********************************************************************
 * Algorithms
 * **********************************************************************/

Result bestTimeToBuyStockBruteForce(
    const int *prices,
    int n
) {
    if (
        prices == NULL
        || n < 2
    ) {
        return (Result){
            .value = 0,
            .valid = false
        };
    }

    int result = 0;

    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            int profit =
                prices[j] - prices[i];

            if (profit > result) {
                result = profit;
            }
        }
    }

    return (Result){
        .value = result,
        .valid = true
    };
}

Result bestTimeToBuyStockOneTraversal(
    const int *prices,
    int n
) {
    if (
        prices == NULL
        || n < 2
    ) {
        return (Result){
            .value = 0,
            .valid = false
        };
    }

    int minimumPrice = prices[0];
    int result = 0;

    for (int i = 1; i < n; i++) {
        if (prices[i] < minimumPrice) {
            minimumPrice = prices[i];
        }

        int profit =
            prices[i] - minimumPrice;

        if (profit > result) {
            result = profit;
        }
    }

    return (Result){
        .value = result,
        .valid = true
    };
}

/* **********************************************************************
 * Test Harness
 * **********************************************************************/

typedef struct TestCase {
    const char *id;
    const int *prices;
    int n;
    int expectedValue;
    bool expectedValid;
    const char *description;
} TestCase;

typedef Result (*StockAlgorithm)(
    const int *prices,
    int n
);

typedef struct MethodCase {
    const char *name;
    StockAlgorithm algorithm;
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
        Result actual =
            method->algorithm(
                tests[i].prices,
                tests[i].n
            );

        bool success =
            actual.valid
            == tests[i].expectedValid
            && actual.value
            == tests[i].expectedValue;

        if (success) {
            passed++;

            printf(
                "PASS %s (%s)\n",
                tests[i].id,
                tests[i].description
            );

            printf(
                "  profit = %d, valid = %s\n",
                actual.value,
                actual.valid ? "true" : "false"
            );
        } else {
            failed++;

            printf(
                "FAIL %s (%s)\n",
                tests[i].id,
                tests[i].description
            );

            printf(
                "  expected = profit %d, valid %s\n",
                tests[i].expectedValue,
                tests[i].expectedValid
                    ? "true"
                    : "false"
            );

            printf(
                "  actual   = profit %d, valid %s\n",
                actual.value,
                actual.valid ? "true" : "false"
            );
        }
    }

    printResults(
        passed,
        failed,
        testCount
    );
}

static void runCrossCheckTests(
    const MethodCase *methods,
    int methodCount,
    const TestCase *tests,
    int testCount
) {
    printSeparator();
    printf("Cross-Algorithm Tests\n");
    printSeparator();

    int passed = 0;
    int failed = 0;

    for (int i = 0; i < testCount; i++) {
        bool success = true;

        Result results[2];

        for (int m = 0; m < methodCount; m++) {
            results[m] =
                methods[m].algorithm(
                    tests[i].prices,
                    tests[i].n
                );

            if (
                results[m].valid
                != tests[i].expectedValid
                || results[m].value
                != tests[i].expectedValue
            ) {
                success = false;
            }
        }

        if (success) {
            passed++;

            printf(
                "PASS %s (%s)\n",
                tests[i].id,
                tests[i].description
            );
        } else {
            failed++;

            printf(
                "FAIL %s (%s)\n",
                tests[i].id,
                tests[i].description
            );

            for (int m = 0; m < methodCount; m++) {
                printf(
                    "  %s: profit %d, valid %s\n",
                    methods[m].name,
                    results[m].value,
                    results[m].valid
                        ? "true"
                        : "false"
                );
            }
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

    for (
        int iteration = 1;
        iteration <= iterations;
        iteration++
    ) {
        seed =
            seed * 1103515245U + 12345U;

        int n =
            (int) (seed % 50U) + 1;

        int *prices =
            malloc(
                (size_t) n
                * sizeof(int)
            );

        if (prices == NULL) {
            printf(
                "Memory allocation failed\n"
            );

            return;
        }

        for (int i = 0; i < n; i++) {
            seed =
                seed * 1103515245U + 12345U;

            prices[i] =
                (int) (seed % 2001U) - 1000;
        }

        Result expected =
            bestTimeToBuyStockBruteForce(
                prices,
                n
            );

        for (int m = 0; m < methodCount; m++) {
            Result actual =
                methods[m].algorithm(
                    prices,
                    n
                );

            if (
                actual.valid
                != expected.valid
                || actual.value
                != expected.value
            ) {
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
                    "prices = ["
                );

                for (int i = 0; i < n; i++) {
                    printf(
                        "%d%s",
                        prices[i],
                        i + 1 < n ? ", " : ""
                    );
                }

                printf("]\n");

                printf(
                    "expected = profit %d, valid %s\n",
                    expected.value,
                    expected.valid
                        ? "true"
                        : "false"
                );

                printf(
                    "actual = profit %d, valid %s\n",
                    actual.value,
                    actual.valid
                        ? "true"
                        : "false"
                );

                free(prices);
                return;
            }
        }

        free(prices);
    }

    printf(
        "All %d randomised tests passed.\n\n",
        iterations
    );
}

/* **********************************************************************
 * Test Data
 * **********************************************************************/

static const int increasing[] = {
    1, 2, 3, 4, 5
};

static const int decreasing[] = {
    7, 6, 4, 3, 1
};

static const int classic[] = {
    7, 1, 5, 3, 6, 4
};

static const int valley[] = {
    2, 4, 1, 7
};

static const int duplicate[] = {
    3, 3, 3, 3
};

static const int negative[] = {
    -5, -10, 0, 5
};

static const int single[] = {
    10
};

static const TestCase tests[] = {
    {
        .id = "A1",
        .prices = increasing,
        .n = 5,
        .expectedValue = 4,
        .expectedValid = true,
        .description =
            "strictly increasing prices"
    },
    {
        .id = "A2",
        .prices = decreasing,
        .n = 5,
        .expectedValue = 0,
        .expectedValid = true,
        .description =
            "strictly decreasing prices"
    },
    {
        .id = "A3",
        .prices = classic,
        .n = 6,
        .expectedValue = 5,
        .expectedValid = true,
        .description =
            "classic example"
    },
    {
        .id = "A4",
        .prices = valley,
        .n = 4,
        .expectedValue = 6,
        .expectedValid = true,
        .description =
            "buy after a lower valley"
    },
    {
        .id = "A5",
        .prices = duplicate,
        .n = 4,
        .expectedValue = 0,
        .expectedValid = true,
        .description =
            "constant prices"
    },
    {
        .id = "A6",
        .prices = negative,
        .n = 4,
        .expectedValue = 15,
        .expectedValid = true,
        .description =
            "negative and positive values"
    },
    {
        .id = "A7",
        .prices = single,
        .n = 1,
        .expectedValue = 0,
        .expectedValid = false,
        .description =
            "single price cannot be sold later"
    },
    {
        .id = "A8",
        .prices = NULL,
        .n = 0,
        .expectedValue = 0,
        .expectedValid = false,
        .description =
            "null array"
    },
    {
        .id = "A9",
        .prices = NULL,
        .n = -1,
        .expectedValue = 0,
        .expectedValid = false,
        .description =
            "negative length"
    }
};

/* **********************************************************************
 * Main Test Suite
 * **********************************************************************/

int main(void) {
    printf(
        "############################################################\n"
    );

    printf(
        "################# BEST TIME TO BUY STOCK ###################\n"
    );

    printf(
        "############################################################\n\n"
    );

    static const MethodCase methods[] = {
        {
            .name = "Brute Force",
            .algorithm =
                bestTimeToBuyStockBruteForce
        },
        {
            .name = "One Traversal",
            .algorithm =
                bestTimeToBuyStockOneTraversal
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

    runCrossCheckTests(
        methods,
        methodCount,
        tests,
        testCount
    );

    runRandomisedTests(
        methods,
        methodCount,
        5000
    );

    return 0;
}