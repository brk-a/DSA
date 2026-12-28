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

/*
 * Checks every pair of vertical lines.
 *
 * The water contained between indexes i and j is:
 *
 *     (j - i) * minimum(array[i], array[j])
 *
 * Time complexity: O(n^2)
 * Space complexity: O(1)
 */
Result container_with_most_water_brute_force(
    const int *array,
    int n
)
{
    if (
        array == NULL
        || n < 2
    ) {
        return (Result){
            .value = 0,
            .valid = false
        };
    }

    int result = 0;

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            int height =
                array[i] < array[j]
                    ? array[i]
                    : array[j];

            int width = j - i;

            int amount = height * width;

            if (amount > result) {
                result = amount;
            }
        }
    }

    return (Result){
        .value = result,
        .valid = true
    };
}

/*
 * Uses two pointers starting at the ends of the array.
 *
 * At each step, calculate the area and move the pointer
 * at the shorter line inward. Moving the taller pointer
 * cannot produce a larger container because the width
 * decreases and the limiting height cannot increase.
 *
 * Time complexity: O(n)
 * Space complexity: O(1)
 */
Result container_with_most_water_two_pointers(
    const int *array,
    int n
)
{
    if (
        array == NULL
        || n < 2
    ) {
        return (Result){
            .value = 0,
            .valid = false
        };
    }

    int left = 0;
    int right = n - 1;
    int result = 0;

    while (left < right) {
        int height =
            array[left] < array[right]
                ? array[left]
                : array[right];

        int width = right - left;

        int amount = height * width;

        if (amount > result) {
            result = amount;
        }

        if (array[left] < array[right]) {
            left++;
        } else {
            right--;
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
    const int *array;
    int n;
    int expected;
    bool expected_valid;
    const char *description;
} TestCase;

typedef Result (*ContainerAlgorithm)(
    const int *array,
    int n
);

typedef struct MethodCase {
    const char *name;
    ContainerAlgorithm algorithm;
} MethodCase;

static void print_separator(void)
{
    printf(
        "============================================================\n"
    );
}

static void print_results(
    int passed,
    int failed,
    int total
)
{
    printf(
        "\nResults: %d passed, %d failed, %d total\n\n",
        passed,
        failed,
        total
    );
}

static void print_array(
    const int *values,
    int n
)
{
    printf("[");

    for (int i = 0; i < n; i++) {
        printf(
            "%d%s",
            values[i],
            i + 1 < n ? ", " : ""
        );
    }

    printf("]");
}

static void run_tests(
    const MethodCase *method,
    const TestCase *tests,
    int test_count
)
{
    print_separator();
    printf("%s\n", method->name);
    print_separator();

    int passed = 0;
    int failed = 0;

    for (int i = 0; i < test_count; i++) {
        Result actual =
            method->algorithm(
                tests[i].array,
                tests[i].n
            );

        bool success =
            actual.valid
            == tests[i].expected_valid
            && actual.value
            == tests[i].expected;

        if (success) {
            passed++;

            printf(
                "PASS %s (%s)\n",
                tests[i].id,
                tests[i].description
            );

            printf(
                "  max water = %d, valid = %s\n",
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
                "  expected = %d, valid = %s\n",
                tests[i].expected,
                tests[i].expected_valid
                    ? "true"
                    : "false"
            );

            printf(
                "  actual   = %d, valid = %s\n",
                actual.value,
                actual.valid ? "true" : "false"
            );
        }
    }

    print_results(
        passed,
        failed,
        test_count
    );
}

static void run_cross_check_tests(
    const MethodCase *methods,
    int method_count,
    const TestCase *tests,
    int test_count
)
{
    print_separator();
    printf("Cross-Algorithm Tests\n");
    print_separator();

    int passed = 0;
    int failed = 0;

    for (int i = 0; i < test_count; i++) {
        bool success = true;
        Result results[2];

        for (int m = 0; m < method_count; m++) {
            results[m] =
                methods[m].algorithm(
                    tests[i].array,
                    tests[i].n
                );

            if (
                results[m].valid
                != tests[i].expected_valid
                || results[m].value
                != tests[i].expected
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

            for (int m = 0; m < method_count; m++) {
                printf(
                    "  %s: max water = %d, valid = %s\n",
                    methods[m].name,
                    results[m].value,
                    results[m].valid
                        ? "true"
                        : "false"
                );
            }
        }
    }

    print_results(
        passed,
        failed,
        test_count
    );
}

static void run_invalid_input_tests(
    const MethodCase *methods,
    int method_count
)
{
    print_separator();
    printf("Invalid Input Tests\n");
    print_separator();

    int passed = 0;
    int failed = 0;

    for (int m = 0; m < method_count; m++) {
        Result result =
            methods[m].algorithm(
                NULL,
                3
            );

        if (
            !result.valid
            && result.value == 0
        ) {
            passed++;

            printf(
                "PASS I1 - %s rejects null array\n",
                methods[m].name
            );
        } else {
            failed++;

            printf(
                "FAIL I1 - %s accepts null array\n",
                methods[m].name
            );
        }

        int array[] = {1, 2, 3};

        result =
            methods[m].algorithm(
                array,
                1
            );

        if (
            !result.valid
            && result.value == 0
        ) {
            passed++;

            printf(
                "PASS I2 - %s rejects one element\n",
                methods[m].name
            );
        } else {
            failed++;

            printf(
                "FAIL I2 - %s accepts one element\n",
                methods[m].name
            );
        }

        result =
            methods[m].algorithm(
                array,
                -1
            );

        if (
            !result.valid
            && result.value == 0
        ) {
            passed++;

            printf(
                "PASS I3 - %s rejects negative length\n",
                methods[m].name
            );
        } else {
            failed++;

            printf(
                "FAIL I3 - %s accepts negative length\n",
                methods[m].name
            );
        }
    }

    print_results(
        passed,
        failed,
        passed + failed
    );
}

static void run_randomised_tests(
    const MethodCase *methods,
    int method_count,
    int iterations
)
{
    print_separator();
    printf("Randomised Cross Checks\n");
    print_separator();

    unsigned int seed = 20261207U;

    for (
        int iteration = 1;
        iteration <= iterations;
        iteration++
    ) {
        seed =
            seed * 1103515245U + 12345U;

        int n =
            (int) (seed % 50U) + 2;

        int *array =
            malloc(
                (size_t) n
                * sizeof(int)
            );

        if (array == NULL) {
            printf(
                "Memory allocation failed\n"
            );

            return;
        }

        for (int i = 0; i < n; i++) {
            seed =
                seed * 1103515245U + 12345U;

            array[i] =
                (int) (seed % 101U);
        }

        Result expected =
            container_with_most_water_brute_force(
                array,
                n
            );

        for (int m = 0; m < method_count; m++) {
            Result actual =
                methods[m].algorithm(
                    array,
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

                printf("array = ");
                print_array(array, n);
                printf("\n");

                printf(
                    "expected = %d, valid = %s\n",
                    expected.value,
                    expected.valid
                        ? "true"
                        : "false"
                );

                printf(
                    "actual = %d, valid = %s\n",
                    actual.value,
                    actual.valid
                        ? "true"
                        : "false"
                );

                free(array);
                return;
            }
        }

        free(array);
    }

    printf(
        "All %d randomised tests passed.\n\n",
        iterations
    );
}

/* **********************************************************************
 * Test Data
 * **********************************************************************/

static const int classic[] = {
    1, 8, 6, 2, 5, 4, 8, 3, 7
};

static const int increasing[] = {
    1, 2, 3, 4, 5
};

static const int decreasing[] = {
    5, 4, 3, 2, 1
};

static const int equal_heights[] = {
    4, 4, 4, 4
};

static const int zeros[] = {
    0, 0, 0, 0
};

static const int two_elements[] = {
    3, 7
};

static const int tall_ends[] = {
    10, 1, 1, 1, 10
};

static const int mixed[] = {
    2, 3, 4, 5, 18, 17, 6
};

static const TestCase tests[] = {
    {
        .id = "A1",
        .array = classic,
        .n = 9,
        .expected = 49,
        .expected_valid = true,
        .description = "classic example"
    },
    {
        .id = "A2",
        .array = increasing,
        .n = 5,
        .expected = 6,
        .expected_valid = true,
        .description = "increasing heights"
    },
    {
        .id = "A3",
        .array = decreasing,
        .n = 5,
        .expected = 6,
        .expected_valid = true,
        .description = "decreasing heights"
    },
    {
        .id = "A4",
        .array = equal_heights,
        .n = 4,
        .expected = 8,
        .expected_valid = true,
        .description = "equal heights"
    },
    {
        .id = "A5",
        .array = zeros,
        .n = 4,
        .expected = 0,
        .expected_valid = true,
        .description = "all zero heights"
    },
    {
        .id = "A6",
        .array = two_elements,
        .n = 2,
        .expected = 3,
        .expected_valid = true,
        .description = "two elements"
    },
    {
        .id = "A7",
        .array = tall_ends,
        .n = 5,
        .expected = 40,
        .expected_valid = true,
        .description = "tall end lines"
    },
    {
        .id = "A8",
        .array = mixed,
        .n = 7,
        .expected = 17,
        .expected_valid = true,
        .description = "mixed heights"
    },
    {
        .id = "E1",
        .array = NULL,
        .n = 0,
        .expected = 0,
        .expected_valid = false,
        .description = "null array"
    },
    {
        .id = "E2",
        .array = NULL,
        .n = 1,
        .expected = 0,
        .expected_valid = false,
        .description = "one element"
    },
    {
        .id = "E3",
        .array = NULL,
        .n = -1,
        .expected = 0,
        .expected_valid = false,
        .description = "negative length"
    }
};

/* **********************************************************************
 * Main Test Suite
 * **********************************************************************/

int main(void)
{
    printf(
        "############################################################\n"
    );

    printf(
        "############### CONTAINER WITH MOST WATER ##################\n"
    );

    printf(
        "############################################################\n\n"
    );

    static const MethodCase methods[] = {
        {
            .name = "Brute Force",
            .algorithm =
                container_with_most_water_brute_force
        },
        {
            .name = "Two Pointers",
            .algorithm =
                container_with_most_water_two_pointers
        }
    };

    int method_count =
        (int) (
            sizeof(methods)
            / sizeof(methods[0])
        );

    int test_count =
        (int) (
            sizeof(tests)
            / sizeof(tests[0])
        );

    for (int i = 0; i < method_count; i++) {
        run_tests(
            &methods[i],
            tests,
            test_count
        );
    }

    run_cross_check_tests(
        methods,
        method_count,
        tests,
        test_count
    );

    run_invalid_input_tests(
        methods,
        method_count
    );

    run_randomised_tests(
        methods,
        method_count,
        5000
    );

    return 0;
}
