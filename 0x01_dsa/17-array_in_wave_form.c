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
 * A non-NULL array with n >= 0 is valid. n == 0 and n == 1 are already
 * in wave form.
 */
static bool valid_input(const int *array, int n)
{
    return array != NULL && n >= 0;
}

static void swap(int *first, int *second)
{
    int temporary = *first;

    *first = *second;
    *second = temporary;
}

/* **********************************************************************
 * Algorithm
 * **********************************************************************/

/*
 * Builds a wave where even indexes are valleys and odd indexes are peaks:
 *
 *     a[0] <= a[1] >= a[2] <= a[3] >= ...
 *
 * For each adjacent pair, swap only when the pair is in the wrong order
 * for its position. One pass is enough because fixing pair i cannot
 * break pair i - 1.
 *
 * Time complexity: O(n)
 * Space complexity: O(1)
 */
Result array_in_wave_form(int *array, int n)
{
    if (!valid_input(array, n)) {
        return invalid_result();
    }
    for (int i = 0; i < n - 1; i++) {
        if (i % 2 == 0) {
            if (array[i] > array[i + 1]) {
                swap(&array[i], &array[i + 1]);
            }
        } else {
            if (array[i] < array[i + 1]) {
                swap(&array[i], &array[i + 1]);
            }
        }
    }
    return valid_result(array);
}

/* **********************************************************************
 * Test Harness
 * **********************************************************************/

typedef struct MethodCase {
    const char *name;
    Result (*algorithm)(int *array, int n);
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

static bool is_wave(const int *values, int n)
{
    for (int i = 0; i < n - 1; i++) {
        if (i % 2 == 0) {
            if (values[i] > values[i + 1]) {
                return false;
            }
        } else {
            if (values[i] < values[i + 1]) {
                return false;
            }
        }
    }
    return true;
}

static int compare(const void *first, const void *second)
{
    int left = *(const int *) first;
    int right = *(const int *) second;

    return (left > right) - (left < right);
}

static bool same_multiset(const int *first, const int *second, int n)
{
    int *sorted_first = NULL;
    int *sorted_second = NULL;
    bool equal;

    if (n == 0) {
        return true;
    }
    sorted_first = malloc((size_t) n * sizeof(int));
    sorted_second = malloc((size_t) n * sizeof(int));
    if (sorted_first == NULL || sorted_second == NULL) {
        free(sorted_first);
        free(sorted_second);
        return false;
    }
    memcpy(sorted_first, first, (size_t) n * sizeof(int));
    memcpy(sorted_second, second, (size_t) n * sizeof(int));
    qsort(sorted_first, (size_t) n, sizeof(int), compare);
    qsort(sorted_second, (size_t) n, sizeof(int), compare);
    equal = arrays_equal(sorted_first, sorted_second, n);
    free(sorted_first);
    free(sorted_second);
    return equal;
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
                      && arrays_equal(work, tests[i].expected, n)
                      && is_wave(work, n)
                      && same_multiset(work, tests[i].input, n);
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

static int run_randomised_tests(const MethodCase *method, int iterations)
{
    unsigned int seed = 20261227U;
    int values[40];
    int original[40];

    print_separator();
    printf("Randomised Wave Checks\n");
    print_separator();
    for (int iteration = 1; iteration <= iterations; iteration++) {
        int n = 0;
        Result actual;

        seed = seed * 1103515245U + 12345U;
        n = (int) (seed % 40U);
        for (int i = 0; i < n; i++) {
            seed = seed * 1103515245U + 12345U;
            values[i] = (int) (seed % 21U) - 10;
        }
        memcpy(original, values, sizeof(int) * (size_t) n);
        actual = method->algorithm(values, n);
        if (!actual.valid || actual.value != values
            || !is_wave(values, n)
            || !same_multiset(values, original, n)) {
            printf("FAILED: iteration %d\n", iteration);
            print_array(original, n);
            printf("\n");
            return 1;
        }
    }
    printf("All %d randomised tests passed.\n\n", iterations);
    return 0;
}

/* **********************************************************************
 * Test Data
 * **********************************************************************/

static const int increasing[] = { 1, 2, 3, 4, 5 };
static const int increasing_out[] = { 1, 3, 2, 5, 4 };
static const int example[] = { 10, 5, 6, 3, 2, 20 };
static const int example_out[] = { 5, 10, 3, 6, 2, 20 };
static const int already[] = { 1, 3, 2, 4, 3, 5 };
static const int already_out[] = { 1, 3, 2, 4, 3, 5 };
static const int decreasing[] = { 5, 4, 3, 2, 1 };
static const int decreasing_out[] = { 4, 5, 2, 3, 1 };
static const int duplicates[] = { 2, 2, 2, 2 };
static const int negatives[] = { -5, -1, -3, -2, -4 };
static const int negatives_out[] = { -5, -1, -3, -2, -4 };
static const int extremes[] = { INT_MIN, INT_MAX, 0, INT_MAX, INT_MIN };
static const int extremes_out[] = { INT_MIN, INT_MAX, 0, INT_MAX, INT_MIN };
static const int single[] = { 7 };
static const int empty[] = { 0 };

static const TestCase tests[] = {
    { "A1", increasing, 5, increasing_out, true, "strictly increasing" },
    { "A2", example, 6, example_out, true, "mixed example" },
    { "A3", already, 6, already_out, true, "already a wave" },
    { "A4", decreasing, 5, decreasing_out, true, "strictly decreasing" },
    { "A5", duplicates, 4, duplicates, true, "all equal" },
    { "A6", negatives, 5, negatives_out, true, "negative values" },
    { "A7", extremes, 5, extremes_out, true, "INT_MIN and INT_MAX" },
    { "A8", single, 1, single, true, "single element" },
    { "A9", empty, 0, empty, true, "zero length" },
    { "E1", NULL, 3, NULL, false, "null with positive n" },
    { "E2", NULL, 0, NULL, false, "null with zero n" },
    { "E3", increasing, -1, NULL, false, "negative length" },
};

/* **********************************************************************
 * Main Test Suite
 * **********************************************************************/

int main(void)
{
    static const MethodCase methods[] = {
        { "Wave Form", array_in_wave_form },
    };
    int method_count = (int) (sizeof(methods) / sizeof(methods[0]));
    int test_count = (int) (sizeof(tests) / sizeof(tests[0]));

    printf("##################### ARRAY IN WAVE FORM #################\n\n");
    for (int i = 0; i < method_count; i++) {
        run_tests(&methods[i], tests, test_count);
    }
    return run_randomised_tests(&methods[0], 5000);
}
