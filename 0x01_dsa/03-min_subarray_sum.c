#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* **********************************************************************
 * Result
 * **********************************************************************/

typedef struct Result {
    int *values;
    bool valid;
} Result;

/* **********************************************************************
 * Algorithms
 * **********************************************************************/

/*
 * Computes result[i] as the product of every element except array[i].
 *
 * Uses two nested loops.
 *
 * Time complexity: O(n^2)
 * Space complexity: O(1)
 */
Result product_sans_self_nested_loops(
    const int *array,
    int n,
    int *result
) {
    if (
        array == NULL
        || result == NULL
        || n <= 0
    ) {
        return (Result){
            .values = NULL,
            .valid = false
        };
    }

    for (int i = 0; i < n; i++) {
        result[i] = 1;
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i != j) {
                result[i] *= array[j];
            }
        }
    }

    return (Result){
        .values = result,
        .valid = true
    };
}

/*
 * Computes result[i] as:
 *
 *     product of array[0..i - 1]
 *   * product of array[i + 1..n - 1]
 *
 * Uses separate prefix and suffix product arrays.
 *
 * Time complexity: O(n)
 * Space complexity: O(n)
 */
Result product_sans_self_prefix_suffix(
    const int *array,
    int n,
    int *result
) {
    if (
        array == NULL
        || result == NULL
        || n <= 0
    ) {
        return (Result){
            .values = NULL,
            .valid = false
        };
    }

    int *prefix =
        malloc(
            (size_t) n
            * sizeof(int)
        );

    int *suffix =
        malloc(
            (size_t) n
            * sizeof(int)
        );

    if (
        prefix == NULL
        || suffix == NULL
    ) {
        free(prefix);
        free(suffix);

        return (Result){
            .values = NULL,
            .valid = false
        };
    }

    /*
     * prefix[i] contains the product of all
     * elements before index i.
     */
    prefix[0] = 1;

    for (int i = 1; i < n; i++) {
        prefix[i] =
            prefix[i - 1]
            * array[i - 1];
    }

    /*
     * suffix[i] contains the product of all
     * elements after index i.
     */
    suffix[n - 1] = 1;

    for (int i = n - 2; i >= 0; i--) {
        suffix[i] =
            suffix[i + 1]
            * array[i + 1];
    }

    for (int i = 0; i < n; i++) {
        result[i] =
            prefix[i]
            * suffix[i];
    }

    free(prefix);
    free(suffix);

    return (Result){
        .values = result,
        .valid = true
    };
}

/*
 * Computes result[i] without allocating prefix
 * or suffix arrays.
 *
 * First pass stores prefix products in result.
 * Second pass multiplies each entry by the
 * suffix product.
 *
 * Time complexity: O(n)
 * Space complexity: O(1)
 */
Result product_sans_self_product_array(
    const int *array,
    int n,
    int *result
) {
    if (
        array == NULL
        || result == NULL
        || n <= 0
    ) {
        return (Result){
            .values = NULL,
            .valid = false
        };
    }

    int prefix = 1;

    for (int i = 0; i < n; i++) {
        result[i] = prefix;
        prefix *= array[i];
    }

    int suffix = 1;

    for (int i = n - 1; i >= 0; i--) {
        result[i] *= suffix;
        suffix *= array[i];
    }

    return (Result){
        .values = result,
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
    const int *expected;
    bool expected_valid;
    const char *description;
} TestCase;

typedef Result (*ProductAlgorithm)(
    const int *array,
    int n,
    int *result
);

typedef struct MethodCase {
    const char *name;
    ProductAlgorithm algorithm;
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

static bool arrays_equal(
    const int *first,
    const int *second,
    int n
)
{
    if (
        first == NULL
        || second == NULL
    ) {
        return false;
    }

    for (int i = 0; i < n; i++) {
        if (first[i] != second[i]) {
            return false;
        }
    }

    return true;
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
        int n = tests[i].n;

        int *actual =
            malloc(
                (size_t) n
                * sizeof(int)
            );

        if (actual == NULL) {
            printf(
                "Memory allocation failed\n"
            );

            return;
        }

        Result result =
            method->algorithm(
                tests[i].array,
                n,
                actual
            );

        bool success =
            result.valid
            == tests[i].expected_valid
            && arrays_equal(
                result.values,
                tests[i].expected,
                n
            );

        if (success) {
            passed++;

            printf(
                "PASS %s (%s)\n",
                tests[i].id,
                tests[i].description
            );

            printf("  result = ");
            print_array(actual, n);
            printf("\n");
        } else {
            failed++;

            printf(
                "FAIL %s (%s)\n",
                tests[i].id,
                tests[i].description
            );

            printf("  expected = ");
            print_array(
                tests[i].expected,
                n
            );

            printf(
                ", valid = %s\n",
                tests[i].expected_valid
                    ? "true"
                    : "false"
            );

            printf("  actual   = ");
            print_array(actual, n);

            printf(
                ", valid = %s\n",
                result.valid
                    ? "true"
                    : "false"
            );
        }

        free(actual);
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
        int n = tests[i].n;

        int *first =
            malloc(
                (size_t) n
                * sizeof(int)
            );

        int *second =
            malloc(
                (size_t) n
                * sizeof(int)
            );

        int *third =
            malloc(
                (size_t) n
                * sizeof(int)
            );

        if (
            first == NULL
            || second == NULL
            || third == NULL
        ) {
            free(first);
            free(second);
            free(third);

            printf(
                "Memory allocation failed\n"
            );

            return;
        }

        Result first_result =
            methods[0].algorithm(
                tests[i].array,
                n,
                first
            );

        Result second_result =
            methods[1].algorithm(
                tests[i].array,
                n,
                second
            );

        Result third_result =
            methods[2].algorithm(
                tests[i].array,
                n,
                third
            );

        bool success =
            first_result.valid
            == second_result.valid
            && second_result.valid
            == third_result.valid
            && arrays_equal(
                first_result.values,
                second_result.values,
                n
            )
            && arrays_equal(
                second_result.values,
                third_result.values,
                n
            );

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

            printf("  nested loops = ");
            print_array(first, n);
            printf("\n");

            printf("  prefix/suffix = ");
            print_array(second, n);
            printf("\n");

            printf("  product array = ");
            print_array(third, n);
            printf("\n");
        }

        free(first);
        free(second);
        free(third);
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
                3,
                NULL
            );

        if (
            !result.valid
            && result.values == NULL
        ) {
            passed++;

            printf(
                "PASS I1 - %s rejects null inputs\n",
                methods[m].name
            );
        } else {
            failed++;

            printf(
                "FAIL I1 - %s accepts null inputs\n",
                methods[m].name
            );
        }

        int array[] = {1, 2, 3};
        int result_buffer[3];

        result =
            methods[m].algorithm(
                array,
                0,
                result_buffer
            );

        if (
            !result.valid
            && result.values == NULL
        ) {
            passed++;

            printf(
                "PASS I2 - %s rejects zero length\n",
                methods[m].name
            );
        } else {
            failed++;

            printf(
                "FAIL I2 - %s accepts zero length\n",
                methods[m].name
            );
        }

        result =
            methods[m].algorithm(
                array,
                -2,
                result_buffer
            );

        if (
            !result.valid
            && result.values == NULL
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

    unsigned int seed = 20261206U;

    for (
        int iteration = 1;
        iteration <= iterations;
        iteration++
    ) {
        seed =
            seed * 1103515245U + 12345U;

        int n =
            (int) (seed % 20U) + 1;

        int *array =
            malloc(
                (size_t) n
                * sizeof(int)
            );

        int *first =
            malloc(
                (size_t) n
                * sizeof(int)
            );

        int *second =
            malloc(
                (size_t) n
                * sizeof(int)
            );

        int *third =
            malloc(
                (size_t) n
                * sizeof(int)
            );

        if (
            array == NULL
            || first == NULL
            || second == NULL
            || third == NULL
        ) {
            free(array);
            free(first);
            free(second);
            free(third);

            printf(
                "Memory allocation failed\n"
            );

            return;
        }

        for (int i = 0; i < n; i++) {
            seed =
                seed * 1103515245U + 12345U;

            array[i] =
                (int) (seed % 11U) - 5;
        }

        Result first_result =
            methods[0].algorithm(
                array,
                n,
                first
            );

        Result second_result =
            methods[1].algorithm(
                array,
                n,
                second
            );

        Result third_result =
            methods[2].algorithm(
                array,
                n,
                third
            );

        bool success =
            first_result.valid
            && second_result.valid
            && third_result.valid
            && arrays_equal(
                first_result.values,
                second_result.values,
                n
            )
            && arrays_equal(
                second_result.values,
                third_result.values,
                n
            );

        if (!success) {
            printf(
                "Randomised test FAILED\n"
            );

            printf(
                "iteration = %d\n",
                iteration
            );

            printf("array = ");
            print_array(array, n);
            printf("\n");

            printf("nested loops = ");
            print_array(first, n);
            printf("\n");

            printf("prefix/suffix = ");
            print_array(second, n);
            printf("\n");

            printf("product array = ");
            print_array(third, n);
            printf("\n");

            free(array);
            free(first);
            free(second);
            free(third);

            return;
        }

        free(array);
        free(first);
        free(second);
        free(third);
    }

    printf(
        "All %d randomised tests passed.\n\n",
        iterations
    );
}

/* **********************************************************************
 * Test Data
 * **********************************************************************/

static const int basic[] = {
    1, 2, 3, 4
};

static const int basic_expected[] = {
    24, 12, 8, 6
};

static const int with_zero[] = {
    1, 2, 0, 4
};

static const int with_zero_expected[] = {
    0, 0, 8, 0
};

static const int two_zeros[] = {
    1, 0, 3, 0
};

static const int two_zeros_expected[] = {
    0, 0, 0, 0
};

static const int negatives[] = {
    -1, 2, -3, 4
};

static const int negatives_expected[] = {
    -24, 12, -8, 6
};

static const int ones[] = {
    1, 1, 1, 1
};

static const int ones_expected[] = {
    1, 1, 1, 1
};

static const int single[] = {
    7
};

static const int single_expected[] = {
    1
};

static const TestCase tests[] = {
    {
        .id = "A1",
        .array = basic,
        .n = 4,
        .expected = basic_expected,
        .expected_valid = true,
        .description = "basic positive values"
    },
    {
        .id = "A2",
        .array = with_zero,
        .n = 4,
        .expected = with_zero_expected,
        .expected_valid = true,
        .description = "one zero"
    },
    {
        .id = "A3",
        .array = two_zeros,
        .n = 4,
        .expected = two_zeros_expected,
        .expected_valid = true,
        .description = "two zeros"
    },
    {
        .id = "A4",
        .array = negatives,
        .n = 4,
        .expected = negatives_expected,
        .expected_valid = true,
        .description = "negative values"
    },
    {
        .id = "A5",
        .array = ones,
        .n = 4,
        .expected = ones_expected,
        .expected_valid = true,
        .description = "all ones"
    },
    {
        .id = "A6",
        .array = single,
        .n = 1,
        .expected = single_expected,
        .expected_valid = true,
        .description = "single element"
    },
    {
        .id = "E1",
        .array = NULL,
        .n = 0,
        .expected = NULL,
        .expected_valid = false,
        .description = "null array"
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
        "#################### PRODUCT SANS SELF #####################\n"
    );

    printf(
        "############################################################\n\n"
    );

    static const MethodCase methods[] = {
        {
            .name = "Nested Loops",
            .algorithm =
                product_sans_self_nested_loops
        },
        {
            .name = "Prefix and Suffix",
            .algorithm =
                product_sans_self_prefix_suffix
        },
        {
            .name = "Product Array",
            .algorithm =
                product_sans_self_product_array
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
