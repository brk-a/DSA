#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* **********************************************************************
 * Result
 * **********************************************************************/

typedef struct Result {
    int value;
    bool valid;
} Result;

static Result invalid_result(void)
{
    return (Result){ .value = 0, .valid = false };
}

static Result valid_result(int value)
{
    return (Result){ .value = value, .valid = true };
}

/*
 * Input is valid when array is not NULL and n > 0. A third largest
 * distinct value may still not exist (fewer than three distinct
 * values); that case is also reported with valid = false.
 */
static bool valid_input(const int *array, int n)
{
    return array != NULL && n > 0;
}

static int compare(const void *first, const void *second)
{
    int left = *(const int *) first;
    int right = *(const int *) second;

    return (left > right) - (left < right);
}

/* **********************************************************************
 * Algorithms
 * **********************************************************************/

/*
 * Sorts a copy in ascending order, then walks down counting distinct
 * values until the third one is found. The caller's array is untouched.
 *
 * Time complexity: O(n log n)
 * Space complexity: O(n)
 */
Result third_largest_sorting(const int *array, int n)
{
    int *sorted = NULL;
    int distinct = 1;
    Result result = invalid_result();

    if (!valid_input(array, n)) {
        return invalid_result();
    }
    sorted = malloc((size_t) n * sizeof(int));
    if (sorted == NULL) {
        return invalid_result();
    }
    memcpy(sorted, array, (size_t) n * sizeof(int));
    qsort(sorted, (size_t) n, sizeof(int), compare);
    for (int i = n - 2; i >= 0; i--) {
        if (sorted[i] != sorted[i + 1]) {
            distinct++;
            if (distinct == 3) {
                result = valid_result(sorted[i]);
                break;
            }
        }
    }
    free(sorted);
    return result;
}

/*
 * Three scans: the largest value, then the largest value below it, then
 * the largest value below that. Duplicates of a maximum are skipped by
 * the strict "less than" comparison.
 *
 * Time complexity: O(n)
 * Space complexity: O(1)
 */
Result third_largest_three_loops(const int *array, int n)
{
    int first = 0;
    int second = 0;
    int third = 0;
    bool has_second = false;
    bool has_third = false;

    if (!valid_input(array, n)) {
        return invalid_result();
    }
    first = array[0];
    for (int i = 1; i < n; i++) {
        if (array[i] > first) {
            first = array[i];
        }
    }
    for (int i = 0; i < n; i++) {
        if (array[i] < first && (!has_second || array[i] > second)) {
            second = array[i];
            has_second = true;
        }
    }
    if (!has_second) {
        return invalid_result();
    }
    for (int i = 0; i < n; i++) {
        if (array[i] < second && (!has_third || array[i] > third)) {
            third = array[i];
            has_third = true;
        }
    }
    return has_third ? valid_result(third) : invalid_result();
}

/*
 * Tracks the top three distinct values in a single scan.
 *
 * Time complexity: O(n)
 * Space complexity: O(1)
 */
Result third_largest_one_loop(const int *array, int n)
{
    int first = 0;
    int second = 0;
    int third = 0;
    bool has_second = false;
    bool has_third = false;

    if (!valid_input(array, n)) {
        return invalid_result();
    }
    first = array[0];
    for (int i = 1; i < n; i++) {
        int value = array[i];

        if (value > first) {
            third = second;
            has_third = has_second;
            second = first;
            has_second = true;
            first = value;
        } else if (value < first) {
            if (!has_second || value > second) {
                third = second;
                has_third = has_second;
                second = value;
                has_second = true;
            } else if (value < second && (!has_third || value > third)) {
                third = value;
                has_third = true;
            }
        }
    }
    return has_third ? valid_result(third) : invalid_result();
}

/* **********************************************************************
 * Test Harness
 * **********************************************************************/

typedef Result (*ThirdLargestAlgorithm)(const int *array, int n);

typedef struct MethodCase {
    const char *name;
    ThirdLargestAlgorithm algorithm;
} MethodCase;

typedef struct TestCase {
    const char *id;
    const int *array;
    int n;
    int expected;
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

static void run_tests(const MethodCase *method, const TestCase *tests,
                      int test_count)
{
    int passed = 0;

    print_separator();
    printf("%s\n", method->name);
    print_separator();
    for (int i = 0; i < test_count; i++) {
        Result actual = method->algorithm(tests[i].array, tests[i].n);
        bool success = actual.valid == tests[i].expected_valid
                       && (!actual.valid || actual.value == tests[i].expected);

        if (success) {
            passed++;
            printf("PASS %s (%s)\n", tests[i].id, tests[i].description);
            printf("  third largest = %d, valid = %s\n", actual.value,
                   actual.valid ? "true" : "false");
        } else {
            printf("FAIL %s (%s)\n", tests[i].id, tests[i].description);
            printf("  expected = %d, valid = %s\n", tests[i].expected,
                   tests[i].expected_valid ? "true" : "false");
            printf("  actual   = %d, valid = %s\n", actual.value,
                   actual.valid ? "true" : "false");
        }
    }
    print_results(passed, test_count - passed, test_count);
}

/* Reference oracle: repeated distinct maxima, O(n^2), no sorting. */
static Result reference_third_largest(const int *array, int n)
{
    int first = array[0];
    int second = 0;
    int third = 0;
    bool has_second = false;
    bool has_third = false;

    for (int i = 1; i < n; i++) {
        if (array[i] > first) {
            first = array[i];
        }
    }
    for (int i = 0; i < n; i++) {
        if (array[i] < first && (!has_second || array[i] > second)) {
            second = array[i];
            has_second = true;
        }
    }
    if (!has_second) {
        return invalid_result();
    }
    for (int i = 0; i < n; i++) {
        if (array[i] < second && (!has_third || array[i] > third)) {
            third = array[i];
            has_third = true;
        }
    }
    return has_third ? valid_result(third) : invalid_result();
}

static int run_randomised_tests(const MethodCase *methods, int method_count,
                                int iterations)
{
    unsigned int seed = 20261219U;
    int values[20];
    int backup[20];

    print_separator();
    printf("Randomised Cross Checks\n");
    print_separator();
    for (int iteration = 1; iteration <= iterations; iteration++) {
        int n = 0;
        Result expected;

        seed = seed * 1103515245U + 12345U;
        n = (int) (seed % 18U) + 1;
        for (int i = 0; i < n; i++) {
            seed = seed * 1103515245U + 12345U;
            values[i] = (int) (seed % 13U) - 6;
        }
        memcpy(backup, values, sizeof(int) * (size_t) n);
        expected = reference_third_largest(values, n);
        for (int m = 0; m < method_count; m++) {
            Result actual = methods[m].algorithm(values, n);
            bool ok = actual.valid == expected.valid
                      && (!actual.valid || actual.value == expected.value)
                      && memcmp(values, backup, sizeof(int) * (size_t) n) == 0;

            if (!ok) {
                printf("FAILED: %s, iteration %d\n", methods[m].name,
                       iteration);
                print_array(backup, n);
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

static const int classic[] = { 3, 2, 1 };
static const int duplicates[] = { 5, 5, 4, 4, 3, 3 };
static const int descending[] = { 9, 7, 5, 3, 1 };
static const int unsorted[] = { 1, 9, 4, 7, 3, 8 };
static const int negatives[] = { -1, -2, -3, -4 };
static const int repeated_max[] = { 10, 10, 10, 9, 8, 7 };
static const int int_mins[] = { INT_MIN, INT_MIN + 1, INT_MIN + 2 };
static const int int_extremes[] = { INT_MAX, INT_MAX - 1, INT_MIN };
static const int two_distinct[] = { 1, 2, 2 };
static const int all_equal[] = { 4, 4, 4, 4 };
static const int single[] = { 42 };
static const int empty[] = { 0 };

static const TestCase tests[] = {
    { "A1", classic, 3, 1, true, "three values" },
    { "A2", duplicates, 6, 3, true, "duplicates of every value" },
    { "A3", descending, 5, 5, true, "descending" },
    { "A4", unsorted, 6, 7, true, "unsorted" },
    { "A5", negatives, 4, -3, true, "all negative" },
    { "A6", repeated_max, 6, 8, true, "maximum repeats" },
    { "A7", int_mins, 3, INT_MIN, true, "INT_MIN family" },
    { "A8", int_extremes, 3, INT_MIN, true, "INT_MAX down to INT_MIN" },
    { "N1", two_distinct, 3, 0, false, "only two distinct values" },
    { "N2", all_equal, 4, 0, false, "all equal" },
    { "N3", single, 1, 0, false, "single element" },
    { "E1", NULL, 3, 0, false, "null array" },
    { "E2", empty, 0, 0, false, "zero length" },
    { "E3", empty, -1, 0, false, "negative length" },
};

/* **********************************************************************
 * Main Test Suite
 * **********************************************************************/

int main(void)
{
    static const MethodCase methods[] = {
        { "Sorting", third_largest_sorting },
        { "Three Loops", third_largest_three_loops },
        { "One Loop", third_largest_one_loop },
    };
    int method_count = (int) (sizeof(methods) / sizeof(methods[0]));
    int test_count = (int) (sizeof(tests) / sizeof(tests[0]));

    printf("################### THIRD LARGEST ELEMENT ################\n\n");
    for (int i = 0; i < method_count; i++) {
        run_tests(&methods[i], tests, test_count);
    }
    return run_randomised_tests(methods, method_count, 5000);
}
