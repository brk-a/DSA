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
    int length;
    bool valid;
} Result;

static Result invalid_result(void)
{
    return (Result){ .value = NULL, .length = 0, .valid = false };
}

static Result valid_result(int *array, int length)
{
    return (Result){ .value = array, .length = length, .valid = true };
}

/*
 * A non-NULL array with n >= 0 is valid, but the array must be sorted in
 * non-decreasing order. Without that contract, equal values may not be
 * adjacent and a linear deduplication would miss them.
 */
static bool valid_input(const int *array, int n)
{
    if (array == NULL || n < 0) {
        return false;
    }
    for (int i = 1; i < n; i++) {
        if (array[i - 1] > array[i]) {
            return false;
        }
    }
    return true;
}

/* **********************************************************************
 * Algorithms
 * **********************************************************************/

/*
 * Builds the set of distinct values in a temporary buffer. Because the
 * input is sorted, a value is new exactly when it differs from the last
 * value already stored. The unique prefix is then copied back.
 *
 * Time complexity: O(n)
 * Space complexity: O(n)
 */
Result remove_duplicates_sorted_set(int *array, int n)
{
    int *unique = NULL;
    int count = 0;

    if (!valid_input(array, n)) {
        return invalid_result();
    }
    if (n == 0) {
        return valid_result(array, 0);
    }
    unique = malloc((size_t) n * sizeof(int));
    if (unique == NULL) {
        return invalid_result();
    }
    for (int i = 0; i < n; i++) {
        if (count == 0 || array[i] != unique[count - 1]) {
            unique[count] = array[i];
            count++;
        }
    }
    memcpy(array, unique, (size_t) count * sizeof(int));
    free(unique);
    return valid_result(array, count);
}

/*
 * Compacts the distinct values directly in the input array. `write` is
 * the length of the unique prefix built so far. The current value is
 * kept only when it differs from the last kept value.
 *
 * Time complexity: O(n)
 * Space complexity: O(1)
 */
Result remove_duplicates_single_traversal(int *array, int n)
{
    int write = 0;

    if (!valid_input(array, n)) {
        return invalid_result();
    }
    for (int i = 0; i < n; i++) {
        if (write == 0 || array[i] != array[write - 1]) {
            array[write] = array[i];
            write++;
        }
    }
    return valid_result(array, write);
}

/* **********************************************************************
 * Test Harness
 * **********************************************************************/

typedef Result (*DeduplicateAlgorithm)(int *array, int n);

typedef struct MethodCase {
    const char *name;
    DeduplicateAlgorithm algorithm;
} MethodCase;

typedef struct TestCase {
    const char *id;
    const int *input;
    int n;
    const int *expected;
    int expected_length;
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
        int *work = NULL;
        Result actual;

        if (tests[i].n >= 0 && tests[i].input != NULL) {
            work = malloc((size_t) (tests[i].n > 0 ? tests[i].n : 1)
                          * sizeof(int));
            if (work == NULL) {
                printf("Memory allocation failed\n");
                return;
            }
            if (tests[i].n > 0) {
                memcpy(work, tests[i].input,
                       (size_t) tests[i].n * sizeof(int));
            }
        }
        actual = method->algorithm(
            tests[i].input == NULL ? NULL : work, tests[i].n);
        bool success = actual.valid == tests[i].expected_valid;

        if (success && actual.valid) {
            success = actual.value == work
                      && actual.length == tests[i].expected_length
                      && arrays_equal(work, tests[i].expected,
                                      actual.length);
        } else if (success) {
            success = actual.value == NULL && actual.length == 0;
        }
        if (success) {
            passed++;
            printf("PASS %s (%s)\n  unique = ", tests[i].id,
                   tests[i].description);
            print_array(work, actual.length);
            printf(", length = %d\n", actual.length);
        } else {
            printf("FAIL %s (%s)\n  expected = ", tests[i].id,
                   tests[i].description);
            print_array(tests[i].expected, tests[i].expected_length);
            printf(", length = %d, valid = %s\n",
                   tests[i].expected_length,
                   tests[i].expected_valid ? "true" : "false");
            printf("  actual   = ");
            print_array(work, actual.length);
            printf(", length = %d, valid = %s\n", actual.length,
                   actual.valid ? "true" : "false");
        }
        free(work);
    }
    print_results(passed, test_count - passed, test_count);
}

static int reference_unique(const int *source, int n, int *target)
{
    int count = 0;

    for (int i = 0; i < n; i++) {
        if (count == 0 || source[i] != target[count - 1]) {
            target[count] = source[i];
            count++;
        }
    }
    return count;
}

static int run_randomised_tests(const MethodCase *methods, int method_count,
                                int iterations)
{
    unsigned int seed = 20261230U;
    int values[50];
    int expected[50];

    print_separator();
    printf("Randomised Cross Checks\n");
    print_separator();
    for (int iteration = 1; iteration <= iterations; iteration++) {
        int n = 0;
        int expected_length = 0;

        seed = seed * 1103515245U + 12345U;
        n = (int) (seed % 50U) + 1;
        seed = seed * 1103515245U + 12345U;
        values[0] = (int) (seed % 21U) - 10;
        for (int i = 1; i < n; i++) {
            seed = seed * 1103515245U + 12345U;
            values[i] = values[i - 1] + (int) (seed % 4U);
        }
        expected_length = reference_unique(values, n, expected);
        for (int m = 0; m < method_count; m++) {
            int work[50];
            Result actual;

            memcpy(work, values, sizeof(int) * (size_t) n);
            actual = methods[m].algorithm(work, n);
            if (!actual.valid || actual.value != work
                || actual.length != expected_length
                || !arrays_equal(work, expected, expected_length)) {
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

static const int example[] = { 1, 1, 2 };
static const int example_out[] = { 1, 2 };
static const int classic[] = { 0, 0, 1, 1, 1, 2, 2, 3, 3, 4 };
static const int classic_out[] = { 0, 1, 2, 3, 4 };
static const int all_same[] = { 5, 5, 5, 5, 5 };
static const int all_same_out[] = { 5 };
static const int no_dupes[] = { -3, -1, 0, 2, 4 };
static const int negatives[] = { -7, -7, -7, -2, -2, 0 };
static const int negatives_out[] = { -7, -2, 0 };
static const int extremes[] = { INT_MIN, INT_MIN, 0, INT_MAX, INT_MAX };
static const int extremes_out[] = { INT_MIN, 0, INT_MAX };
static const int single[] = { 8 };
static const int empty[] = { 0 };
static const int unsorted[] = { 2, 1, 2 };

static const TestCase tests[] = {
    { "A1", example, 3, example_out, 2, true, "small duplicate" },
    { "A2", classic, 10, classic_out, 5, true, "classic sorted array" },
    { "A3", all_same, 5, all_same_out, 1, true, "all values equal" },
    { "A4", no_dupes, 5, no_dupes, 5, true, "no duplicates" },
    { "A5", negatives, 6, negatives_out, 3, true, "negative duplicates" },
    { "A6", extremes, 5, extremes_out, 3, true, "INT_MIN and INT_MAX" },
    { "A7", single, 1, single, 1, true, "single element" },
    { "A8", empty, 0, empty, 0, true, "zero length" },
    { "E1", NULL, 3, NULL, 0, false, "null array" },
    { "E2", example, -1, NULL, 0, false, "negative length" },
    { "E3", unsorted, 3, NULL, 0, false, "array is not sorted" },
};

/* **********************************************************************
 * Main Test Suite
 * **********************************************************************/

int main(void)
{
    static const MethodCase methods[] = {
        { "Sorted Set", remove_duplicates_sorted_set },
        { "Single Traversal", remove_duplicates_single_traversal },
    };
    int method_count = (int) (sizeof(methods) / sizeof(methods[0]));
    int test_count = (int) (sizeof(tests) / sizeof(tests[0]));

    printf("################# REMOVE DUPLICATES SORTED ##############\n\n");
    for (int i = 0; i < method_count; i++) {
        run_tests(&methods[i], tests, test_count);
    }
    return run_randomised_tests(methods, method_count, 5000);
}
