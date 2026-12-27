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

static Result valid_result(int *array)
{
    return (Result){ .value = array, .valid = true };
}

/*
 * A non-NULL array with n >= 0 is valid. n == 0 moves nothing and is
 * still a successful call.
 */
static bool valid_input(const int *array, int n)
{
    return array != NULL && n >= 0;
}

/* **********************************************************************
 * Algorithms
 * **********************************************************************/

/*
 * Copies every non-zero value into a temporary buffer, fills the rest
 * with zeros, then copies the buffer back. Stable: non-zero values keep
 * their original relative order.
 *
 * Time complexity: O(n)
 * Space complexity: O(n)
 */
Result move_zeroes_to_end_temporary_array(int *array, int n)
{
    int *temporary = NULL;
    int write = 0;

    if (!valid_input(array, n)) {
        return invalid_result();
    }
    if (n == 0) {
        return valid_result(array);
    }
    temporary = malloc((size_t) n * sizeof(int));
    if (temporary == NULL) {
        return invalid_result();
    }
    for (int i = 0; i < n; i++) {
        if (array[i] != 0) {
            temporary[write] = array[i];
            write++;
        }
    }
    while (write < n) {
        temporary[write] = 0;
        write++;
    }
    for (int i = 0; i < n; i++) {
        array[i] = temporary[i];
    }
    free(temporary);
    return valid_result(array);
}

/*
 * First pass compacts every non-zero value to the front; second pass
 * fills the remaining slots with zeros.
 *
 * Time complexity: O(n)
 * Space complexity: O(1)
 */
Result move_zeroes_to_end_two_traversals(int *array, int n)
{
    int write = 0;

    if (!valid_input(array, n)) {
        return invalid_result();
    }
    for (int i = 0; i < n; i++) {
        if (array[i] != 0) {
            array[write] = array[i];
            write++;
        }
    }
    while (write < n) {
        array[write] = 0;
        write++;
    }
    return valid_result(array);
}

/*
 * Swaps each non-zero value into the next free slot. If write == i the
 * swap is a no-op. Stable because non-zero values are placed in the
 * same order they are encountered.
 *
 * Time complexity: O(n)
 * Space complexity: O(1)
 */
Result move_zeroes_to_end_one_traversal(int *array, int n)
{
    int write = 0;

    if (!valid_input(array, n)) {
        return invalid_result();
    }
    for (int i = 0; i < n; i++) {
        if (array[i] != 0) {
            int temporary = array[i];

            array[i] = array[write];
            array[write] = temporary;
            write++;
        }
    }
    return valid_result(array);
}

/* **********************************************************************
 * Test Harness
 * **********************************************************************/

typedef Result (*MoveZeroesAlgorithm)(int *array, int n);

typedef struct MethodCase {
    const char *name;
    MoveZeroesAlgorithm algorithm;
} MethodCase;

typedef struct TestCase {
    const char *id;
    const int *input;
    int n;
    const int *expected;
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
        int n = tests[i].n;
        int *work = NULL;
        bool success;

        if (n >= 0) {
            work = malloc((size_t) (n > 0 ? n : 1) * sizeof(int));
            if (work == NULL) {
                printf("Memory allocation failed\n");
                return;
            }
            if (n > 0 && tests[i].input != NULL) {
                memcpy(work, tests[i].input, (size_t) n * sizeof(int));
            }
        }
        Result actual = method->algorithm(
            tests[i].input == NULL ? NULL : work, n);
        success = actual.valid == tests[i].expected_valid;
        if (success && actual.valid) {
            success = actual.value == work
                      && arrays_equal(work, tests[i].expected, n);
        } else if (success) {
            success = actual.value == NULL;
        }
        if (success) {
            passed++;
            printf("PASS %s (%s)\n  result = ", tests[i].id,
                   tests[i].description);
            print_array(work, n);
            printf("\n");
        } else {
            printf("FAIL %s (%s)\n  expected = ", tests[i].id,
                   tests[i].description);
            print_array(tests[i].expected, n);
            printf(", valid = %s\n  actual   = ",
                   tests[i].expected_valid ? "true" : "false");
            print_array(work, n);
            printf(", valid = %s\n", actual.valid ? "true" : "false");
        }
        free(work);
    }
    print_results(passed, test_count - passed, test_count);
}

/* Reference: stable compaction, independent of the three methods. */
static void reference_move_zeroes(const int *source, int *target, int n)
{
    int write = 0;

    for (int i = 0; i < n; i++) {
        if (source[i] != 0) {
            target[write] = source[i];
            write++;
        }
    }
    while (write < n) {
        target[write] = 0;
        write++;
    }
}

static int run_randomised_tests(const MethodCase *methods, int method_count,
                                int iterations)
{
    unsigned int seed = 20261226U;
    int values[40];
    int expected[40];

    print_separator();
    printf("Randomised Cross Checks\n");
    print_separator();
    for (int iteration = 1; iteration <= iterations; iteration++) {
        int n = 0;

        seed = seed * 1103515245U + 12345U;
        n = (int) (seed % 40U);
        for (int i = 0; i < n; i++) {
            seed = seed * 1103515245U + 12345U;
            values[i] = (int) (seed % 7U) - 3;
        }
        reference_move_zeroes(values, expected, n);
        for (int m = 0; m < method_count; m++) {
            int work[40];
            Result actual;

            memcpy(work, values, sizeof(int) * (size_t) n);
            actual = methods[m].algorithm(work, n);
            if (!actual.valid || actual.value != work
                || !arrays_equal(work, expected, n)) {
                printf("FAILED: %s, iteration %d\n", methods[m].name,
                       iteration);
                print_array(values, n);
                printf("\n");
                return 1;
            }
        }
    }
    printf("All %d randomised tests passed.\n\n", iterations);
    return 0;
}

/* **********************************************************************
 * Test Data
 * **********************************************************************/

static const int classic[] = { 0, 1, 0, 3, 12 };
static const int classic_out[] = { 1, 3, 12, 0, 0 };
static const int separated[] = { 0, 0, 1, 2, 3 };
static const int separated_out[] = { 1, 2, 3, 0, 0 };
static const int middle[] = { 1, 0, 2, 0, 3 };
static const int middle_out[] = { 1, 2, 3, 0, 0 };
static const int all_zero[] = { 0, 0, 0, 0 };
static const int no_zero[] = { 4, 5, 6 };
static const int duplicates[] = { 1, 0, 1, 0, 1 };
static const int duplicates_out[] = { 1, 1, 1, 0, 0 };
static const int negatives[] = { -1, 0, -2, 0, -3 };
static const int negatives_out[] = { -1, -2, -3, 0, 0 };
static const int extremes[] = { 0, INT_MIN, 0, INT_MAX };
static const int extremes_out[] = { INT_MIN, INT_MAX, 0, 0 };
static const int single_zero[] = { 0 };
static const int empty[] = { 0 };

static const TestCase tests[] = {
    { "A1", classic, 5, classic_out, true, "classic example" },
    { "A2", separated, 5, separated_out, true, "zeros at the front" },
    { "A3", middle, 5, middle_out, true, "zeros in the middle" },
    { "A4", all_zero, 4, all_zero, true, "all zeros" },
    { "A5", no_zero, 3, no_zero, true, "no zeros" },
    { "A6", duplicates, 5, duplicates_out, true, "stable order with duplicates" },
    { "A7", negatives, 5, negatives_out, true, "negative non-zero values" },
    { "A8", extremes, 4, extremes_out, true, "INT_MIN and INT_MAX" },
    { "A9", single_zero, 1, single_zero, true, "single zero" },
    { "A10", empty, 0, empty, true, "zero length" },
    { "E1", NULL, 3, NULL, false, "null with positive n" },
    { "E2", NULL, 0, NULL, false, "null with zero n" },
    { "E3", classic, -1, NULL, false, "negative length" },
};

/* **********************************************************************
 * Main Test Suite
 * **********************************************************************/

int main(void)
{
    static const MethodCase methods[] = {
        { "Temporary Array", move_zeroes_to_end_temporary_array },
        { "Two Traversals", move_zeroes_to_end_two_traversals },
        { "One Traversal", move_zeroes_to_end_one_traversal },
    };
    int method_count = (int) (sizeof(methods) / sizeof(methods[0]));
    int test_count = (int) (sizeof(tests) / sizeof(tests[0]));

    printf("################## MOVE ZEROES TO END ####################\n\n");
    for (int i = 0; i < method_count; i++) {
        run_tests(&methods[i], tests, test_count);
    }
    return run_randomised_tests(methods, method_count, 5000);
}
