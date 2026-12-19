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
 * Input is valid when array is not NULL and n > 0. A second largest
 * distinct value may still not exist (for example, all elements are
 * equal); the functions report that case with valid = false too.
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
 * Sorts a copy, then scans down from the end for the first value
 * different from the maximum. The caller's array is not modified.
 *
 * Time complexity: O(n log n)
 * Space complexity: O(n)
 */
Result second_largest_sorting(const int *array, int n)
{
    int *sorted = NULL;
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
        if (sorted[i] != sorted[n - 1]) {
            result = valid_result(sorted[i]);
            break;
        }
    }
    free(sorted);
    return result;
}

/*
 * Pass 1 finds the largest value. Pass 2 finds the largest value
 * that is different from it.
 *
 * Time complexity: O(n)
 * Space complexity: O(1)
 */
Result second_largest_two_pass(const int *array, int n)
{
    int largest = 0;
    int second = 0;
    bool found = false;

    if (!valid_input(array, n)) {
        return invalid_result();
    }
    largest = array[0];
    for (int i = 1; i < n; i++) {
        if (array[i] > largest) {
            largest = array[i];
        }
    }
    for (int i = 0; i < n; i++) {
        if (array[i] != largest && (!found || array[i] > second)) {
            second = array[i];
            found = true;
        }
    }
    return found ? valid_result(second) : invalid_result();
}

/*
 * Tracks the largest and second largest distinct values in one scan.
 *
 * Time complexity: O(n)
 * Space complexity: O(1)
 */
Result second_largest_one_pass(const int *array, int n)
{
    int largest = 0;
    int second = 0;
    bool found = false;

    if (!valid_input(array, n)) {
        return invalid_result();
    }
    largest = array[0];
    for (int i = 1; i < n; i++) {
        if (array[i] > largest) {
            second = largest;
            found = true;
            largest = array[i];
        } else if (array[i] < largest && (!found || array[i] > second)) {
            second = array[i];
            found = true;
        }
    }
    return found ? valid_result(second) : invalid_result();
}

/* **********************************************************************
 * Test Harness
 * **********************************************************************/

typedef Result (*SecondLargestAlgorithm)(const int *array, int n);

typedef struct MethodCase {
    const char *name;
    SecondLargestAlgorithm algorithm;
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
            printf("  second largest = %d, valid = %s\n", actual.value,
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

/* Reference oracle: O(n^2), no sorting, no sentinels. */
static Result reference_second_largest(const int *array, int n)
{
    int largest = array[0];
    Result result = invalid_result();

    for (int i = 1; i < n; i++) {
        if (array[i] > largest) {
            largest = array[i];
        }
    }
    for (int i = 0; i < n; i++) {
        if (array[i] < largest
            && (!result.valid || array[i] > result.value)) {
            result = valid_result(array[i]);
        }
    }
    return result;
}

static int run_randomised_tests(const MethodCase *methods, int method_count,
                                int iterations)
{
    unsigned int seed = 20261218U;
    int values[16];
    int backup[16];

    print_separator();
    printf("Randomised Cross Checks\n");
    print_separator();
    for (int iteration = 1; iteration <= iterations; iteration++) {
        int n = 0;
        Result expected;

        seed = seed * 1103515245U + 12345U;
        n = (int) (seed % 15U) + 1;
        for (int i = 0; i < n; i++) {
            seed = seed * 1103515245U + 12345U;
            values[i] = (int) (seed % 21U) - 10;
        }
        memcpy(backup, values, sizeof(int) * (size_t) n);
        expected = reference_second_largest(values, n);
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

static const int classic[] = { 12, 35, 1, 10, 34, 1 };
static const int max_twice[] = { 10, 5, 10 };
static const int ascending[] = { 1, 2, 3, 4, 5 };
static const int descending[] = { 5, 4, 3, 2, 1 };
static const int two_values[] = { 1, 2 };
static const int all_equal[] = { 7, 7, 7 };
static const int single[] = { 9 };
static const int negatives[] = { -5, -1, -3 };
static const int minus_one[] = { -1, -1, -2 };
static const int zeros_and_negative[] = { 0, 0, -4 };
static const int int_extremes[] = { INT_MIN, INT_MAX };
static const int all_int_min[] = { INT_MIN, INT_MIN };
static const int int_min_pair[] = { INT_MIN, INT_MIN + 1, INT_MIN };

static const TestCase tests[] = {
    { "A1", classic, 6, 34, true, "classic example" },
    { "A2", max_twice, 3, 5, true, "maximum appears twice" },
    { "A3", ascending, 5, 4, true, "ascending" },
    { "A4", descending, 5, 4, true, "descending" },
    { "A5", two_values, 2, 1, true, "two distinct values" },
    { "A6", negatives, 3, -3, true, "all negative" },
    { "A7", minus_one, 3, -2, true, "-1 is a real value, not a sentinel" },
    { "A8", zeros_and_negative, 3, -4, true, "zeros and a negative" },
    { "A9", int_extremes, 2, INT_MIN, true, "INT_MIN and INT_MAX" },
    { "A10", int_min_pair, 3, INT_MIN, true, "values next to INT_MIN" },
    { "N1", all_equal, 3, 0, false, "all elements equal" },
    { "N2", single, 1, 0, false, "single element" },
    { "N3", all_int_min, 2, 0, false, "all INT_MIN" },
    { "E1", NULL, 3, 0, false, "null array" },
    { "E2", classic, 0, 0, false, "zero length" },
    { "E3", classic, -1, 0, false, "negative length" },
};

/* **********************************************************************
 * Main Test Suite
 * **********************************************************************/

int main(void)
{
    static const MethodCase methods[] = {
        { "Sorting", second_largest_sorting },
        { "Two Pass", second_largest_two_pass },
        { "One Pass", second_largest_one_pass },
    };
    int method_count = (int) (sizeof(methods) / sizeof(methods[0]));
    int test_count = (int) (sizeof(tests) / sizeof(tests[0]));

    printf("################## SECOND LARGEST ELEMENT ################\n\n");
    for (int i = 0; i < method_count; i++) {
        run_tests(&methods[i], tests, test_count);
    }
    return run_randomised_tests(methods, method_count, 5000);
}
