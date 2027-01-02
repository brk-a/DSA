#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* **********************************************************************
 * Result
 * **********************************************************************/

typedef struct Result {
    int *value;
    bool valid;
} Result;

static Result invalid_result(void)
{
    return (Result){ .value = NULL, .valid = false };
}

static Result valid_result(int *values)
{
    return (Result){ .value = values, .valid = true };
}

/* **********************************************************************
 * Algorithms
 * **********************************************************************/

/*
 * A leader is an element that is greater than or equal to every element
 * to its right. The last element is always a leader. The output keeps
 * the original left-to-right order.
 *
 * Time complexity: O(n^2)
 * Space complexity: O(n) for the result
 */
Result array_leaders_nested_loops(const int *array, int n, int *result_size)
{
    int *result = NULL;
    int count = 0;

    if (result_size == NULL) {
        return invalid_result();
    }
    *result_size = 0;
    if (array == NULL || n < 0) {
        return invalid_result();
    }
    if (n == 0) {
        return valid_result(NULL);
    }
    result = malloc((size_t) n * sizeof(int));
    if (result == NULL) {
        return invalid_result();
    }
    for (int i = 0; i < n; i++) {
        int j = i + 1;

        while (j < n && array[i] >= array[j]) {
            j++;
        }
        if (j == n) {
            result[count] = array[i];
            count++;
        }
    }
    *result_size = count;
    return valid_result(result);
}

/*
 * Scans from right to left while tracking the maximum seen so far. A
 * value is a leader when it is at least that maximum. The collected
 * leaders are reversed into their original left-to-right order.
 *
 * Time complexity: O(n)
 * Space complexity: O(n) for the result
 */
Result array_leaders_suffix_max(const int *array, int n, int *result_size)
{
    int *result = NULL;
    int count = 0;
    int max_right = 0;

    if (result_size == NULL) {
        return invalid_result();
    }
    *result_size = 0;
    if (array == NULL || n < 0) {
        return invalid_result();
    }
    if (n == 0) {
        return valid_result(NULL);
    }
    result = malloc((size_t) n * sizeof(int));
    if (result == NULL) {
        return invalid_result();
    }
    max_right = array[n - 1];
    result[count] = max_right;
    count++;
    for (int i = n - 2; i >= 0; i--) {
        if (array[i] >= max_right) {
            max_right = array[i];
            result[count] = max_right;
            count++;
        }
    }
    for (int i = 0; i < count / 2; i++) {
        int temporary = result[i];

        result[i] = result[count - i - 1];
        result[count - i - 1] = temporary;
    }
    *result_size = count;
    return valid_result(result);
}

/* **********************************************************************
 * Test Harness
 * **********************************************************************/

typedef Result (*LeaderAlgorithm)(const int *array, int n, int *result_size);

typedef struct MethodCase {
    const char *name;
    LeaderAlgorithm algorithm;
} MethodCase;

typedef struct TestCase {
    const char *id;
    const int *input;
    int n;
    const int *expected;
    int expected_size;
    bool expected_valid;
    const char *description;
} TestCase;

static void print_separator(void)
{
    printf("============================================================\n");
}

static void print_results(int passed, int failed, int total)
{
    printf("\nResults: %d passed, %d failed, %d total\n\n", passed, failed,
           total);
}

static void print_array(const int *values, int n)
{
    if (values == NULL) {
        n = 0;
    }
    printf("[");
    for (int i = 0; i < n; i++) {
        printf("%d%s", values[i], i + 1 < n ? ", " : "");
    }
    printf("]");
}

static bool arrays_equal(const int *first, const int *second, int n)
{
    for (int i = 0; i < n; i++) {
        if (first[i] != second[i]) {
            return false;
        }
    }
    return true;
}

static void run_tests(const MethodCase *method, const TestCase *tests,
                      int test_count)
{
    int passed = 0;

    print_separator();
    printf("%s\n", method->name);
    print_separator();
    for (int i = 0; i < test_count; i++) {
        int size = -1;
        Result actual = method->algorithm(
            tests[i].input, tests[i].n,
            tests[i].id[0] == 'E' && tests[i].id[1] == '3' ? NULL : &size);
        bool success = actual.valid == tests[i].expected_valid;

        if (success && actual.valid) {
            success = size == tests[i].expected_size
                      && arrays_equal(actual.value, tests[i].expected, size);
        } else if (success) {
            success = actual.value == NULL;
        }
        if (success) {
            passed++;
            printf("PASS %s (%s)\n  leaders = ", tests[i].id,
                   tests[i].description);
            print_array(actual.value, size >= 0 ? size : 0);
            printf(", size = %d\n", size);
        } else {
            printf("FAIL %s (%s)\n  expected = ", tests[i].id,
                   tests[i].description);
            print_array(tests[i].expected, tests[i].expected_size);
            printf(", size = %d, valid = %s\n", tests[i].expected_size,
                   tests[i].expected_valid ? "true" : "false");
            printf("  actual   = ");
            print_array(actual.value, size >= 0 ? size : 0);
            printf(", size = %d, valid = %s\n", size,
                   actual.valid ? "true" : "false");
        }
        free(actual.value);
    }
    print_results(passed, test_count - passed, test_count);
}

static int reference_leaders(const int *source, int n, int *target)
{
    int count = 0;
    int max_right = 0;

    if (n == 0) {
        return 0;
    }
    max_right = source[n - 1];
    target[count] = max_right;
    count++;
    for (int i = n - 2; i >= 0; i--) {
        if (source[i] >= max_right) {
            max_right = source[i];
            target[count] = max_right;
            count++;
        }
    }
    for (int i = 0; i < count / 2; i++) {
        int temporary = target[i];

        target[i] = target[count - i - 1];
        target[count - i - 1] = temporary;
    }
    return count;
}

static int run_randomised_tests(const MethodCase *methods, int method_count,
                                int iterations)
{
    unsigned int seed = 20270101U;
    int values[60];
    int expected[60];

    print_separator();
    printf("Randomised Cross Checks\n");
    print_separator();
    for (int iteration = 1; iteration <= iterations; iteration++) {
        int n = 0;
        int expected_size = 0;

        seed = seed * 1103515245U + 12345U;
        n = (int) (seed % 60U);
        for (int i = 0; i < n; i++) {
            seed = seed * 1103515245U + 12345U;
            values[i] = (int) (seed % 21U) - 10;
        }
        expected_size = reference_leaders(values, n, expected);
        for (int m = 0; m < method_count; m++) {
            int size = -1;
            Result actual = methods[m].algorithm(values, n, &size);

            if (!actual.valid || size != expected_size
                || !arrays_equal(actual.value, expected, expected_size)) {
                printf("FAILED: %s, iteration %d\n", methods[m].name,
                       iteration);
                print_array(values, n);
                printf("\n");
                free(actual.value);
                return 1;
            }
            free(actual.value);
        }
    }
    printf("All %d randomised tests passed.\n\n", iterations);
    return 0;
}

/* **********************************************************************
 * Test Data
 * **********************************************************************/

static const int classic[] = { 16, 17, 4, 3, 5, 2 };
static const int classic_out[] = { 17, 5, 2 };
static const int increasing[] = { 1, 2, 3, 4, 5 };
static const int increasing_out[] = { 5 };
static const int decreasing[] = { 5, 4, 3, 2, 1 };
static const int decreasing_out[] = { 5, 4, 3, 2, 1 };
static const int equal[] = { 5, 5, 5 };
static const int duplicate_leaders[] = { 1, 2, 2, 1 };
static const int duplicate_leaders_out[] = { 2, 2, 1 };
static const int negatives[] = { -1, -2, -3, -4 };
static const int negatives_out[] = { -1, -2, -3, -4 };
static const int mixed_duplicate[] = { 10, 10, 5 };
static const int mixed_duplicate_out[] = { 10, 10, 5 };
static const int single[] = { 42 };
static const int empty[] = { 0 };
static const int extremes[] = { INT_MIN, INT_MAX, 0, INT_MAX };
static const int extremes_out[] = { INT_MAX, INT_MAX };

static const TestCase tests[] = {
    { "A1", classic, 6, classic_out, 3, true, "classic leaders" },
    { "A2", increasing, 5, increasing_out, 1, true, "strictly increasing" },
    { "A3", decreasing, 5, decreasing_out, 5, true, "strictly decreasing" },
    { "A4", equal, 3, equal, 3, true, "all equal" },
    { "A5", duplicate_leaders, 4, duplicate_leaders_out, 3, true, "duplicate maximum" },
    { "A6", negatives, 4, negatives_out, 4, true, "all negative" },
    { "A7", mixed_duplicate, 3, mixed_duplicate_out, 3, true, "duplicate at front" },
    { "A8", single, 1, single, 1, true, "single element" },
    { "A9", empty, 0, empty, 0, true, "zero length" },
    { "A10", extremes, 4, extremes_out, 2, true, "integer extremes" },
    { "E1", NULL, 3, NULL, 0, false, "null array" },
    { "E2", classic, -1, NULL, 0, false, "negative length" },
    { "E3", classic, 6, NULL, 0, false, "null result size" },
};

/* **********************************************************************
 * Main Test Suite
 * **********************************************************************/

int main(void)
{
    static const MethodCase methods[] = {
        { "Nested Loops", array_leaders_nested_loops },
        { "Suffix Maximum", array_leaders_suffix_max },
    };
    int method_count = (int) (sizeof(methods) / sizeof(methods[0]));
    int test_count = (int) (sizeof(tests) / sizeof(tests[0]));

    printf("#################### ARRAY LEADERS ######################\n\n");
    for (int i = 0; i < method_count; i++) {
        run_tests(&methods[i], tests, test_count);
    }
    return run_randomised_tests(methods, method_count, 5000);
}
