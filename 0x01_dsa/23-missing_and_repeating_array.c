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

/*
 * The array has n elements, each in 1..n, with exactly one value
 * repeated once and exactly one value absent.
 */
static bool valid_input(const int *array, int n)
{
    if (array == NULL || n < 2) {
        return false;
    }
    for (int i = 0; i < n; i++) {
        if (array[i] < 1 || array[i] > n) {
            return false;
        }
    }
    return true;
}

static Result make_pair(int missing, int repeating)
{
    int *values = malloc(2 * sizeof(int));

    if (values == NULL) {
        return invalid_result();
    }
    values[0] = missing;
    values[1] = repeating;
    return valid_result(values);
}

static int absolute_value(int value)
{
    return value < 0 ? -value : value;
}

/* **********************************************************************
 * Algorithms
 * **********************************************************************/

/*
 * Counts how often each value appears. A count of zero identifies the
 * missing value, and a count of two identifies the repeating value.
 *
 * Time complexity: O(n)
 * Space complexity: O(n)
 */
Result missing_and_repeating_frequency_array(int *array, int n)
{
    int *frequency = NULL;
    int missing = 0;
    int repeating = 0;

    if (!valid_input(array, n)) {
        return invalid_result();
    }
    frequency = calloc((size_t) n + 1, sizeof(int));
    if (frequency == NULL) {
        return invalid_result();
    }
    for (int i = 0; i < n; i++) {
        frequency[array[i]]++;
    }
    for (int value = 1; value <= n; value++) {
        if (frequency[value] == 0) {
            missing = value;
        } else if (frequency[value] == 2) {
            repeating = value;
        }
    }
    free(frequency);
    return make_pair(missing, repeating);
}

/*
 * Uses the sign of array[index] as a visited marker. The first time an
 * index is reached it is made negative; reaching it again means its
 * value repeats. The only index left positive is the missing value.
 * Signs are restored before returning so the caller's array is intact.
 *
 * Time complexity: O(n)
 * Space complexity: O(1) auxiliary
 */
Result missing_and_repeating_array_marking(int *array, int n)
{
    int missing = 0;
    int repeating = 0;
    Result result;

    if (!valid_input(array, n)) {
        return invalid_result();
    }
    for (int i = 0; i < n; i++) {
        int value = absolute_value(array[i]);
        int index = value - 1;

        if (array[index] > 0) {
            array[index] = -array[index];
        } else {
            repeating = value;
        }
    }
    for (int i = 0; i < n; i++) {
        if (array[i] > 0) {
            missing = i + 1;
        }
    }
    for (int i = 0; i < n; i++) {
        if (array[i] < 0) {
            array[i] = -array[i];
        }
    }
    result = make_pair(missing, repeating);
    return result;
}

/*
 * Let M be missing and R repeating. Comparing the actual sum with
 * 1 + 2 + ... + n gives M - R, and comparing the sum of squares gives
 * M^2 - R^2. Dividing gives M + R, from which both values follow.
 *
 * Time complexity: O(n)
 * Space complexity: O(1)
 */
Result missing_and_repeating_two_equations(int *array, int n)
{
    long long actual_sum = 0;
    long long actual_squares = 0;
    long long expected_sum = 0;
    long long expected_squares = 0;
    long long difference = 0;
    long long square_difference = 0;
    long long sum_pair = 0;
    long long missing = 0;
    long long repeating = 0;

    if (!valid_input(array, n)) {
        return invalid_result();
    }
    for (int i = 0; i < n; i++) {
        long long value = array[i];

        actual_sum += value;
        actual_squares += value * value;
    }
    expected_sum = (long long) n * (n + 1) / 2;
    expected_squares = (long long) n * (n + 1) * (2LL * n + 1) / 6;
    difference = expected_sum - actual_sum;
    square_difference = expected_squares - actual_squares;
    if (difference == 0) {
        return invalid_result();
    }
    sum_pair = square_difference / difference;
    missing = (difference + sum_pair) / 2;
    repeating = missing - difference;
    return make_pair((int) missing, (int) repeating);
}

/*
 * XOR of the array and 1..n leaves missing XOR repeating. A set bit in
 * that value separates the two numbers into different groups; XORing
 * each group with the matching range values yields the two candidates.
 * A sum comparison then identifies which candidate is missing.
 *
 * Time complexity: O(n)
 * Space complexity: O(1)
 */
Result missing_and_repeating_xor(int *array, int n)
{
    int xor_all = 0;
    int set_bit = 0;
    int first = 0;
    int second = 0;
    long long actual_sum = 0;
    long long expected_sum = 0;
    long long difference = 0;
    int missing = 0;
    int repeating = 0;

    if (!valid_input(array, n)) {
        return invalid_result();
    }
    for (int i = 0; i < n; i++) {
        xor_all ^= array[i];
        actual_sum += array[i];
    }
    for (int value = 1; value <= n; value++) {
        xor_all ^= value;
    }
    if (xor_all == 0) {
        return invalid_result();
    }
    set_bit = xor_all & -xor_all;
    for (int i = 0; i < n; i++) {
        if ((array[i] & set_bit) != 0) {
            first ^= array[i];
        } else {
            second ^= array[i];
        }
    }
    for (int value = 1; value <= n; value++) {
        if ((value & set_bit) != 0) {
            first ^= value;
        } else {
            second ^= value;
        }
    }
    expected_sum = (long long) n * (n + 1) / 2;
    difference = actual_sum - expected_sum;
    if ((long long) first - second == difference) {
        repeating = first;
        missing = second;
    } else {
        repeating = second;
        missing = first;
    }
    return make_pair(missing, repeating);
}

/* **********************************************************************
 * Test Harness
 * **********************************************************************/

typedef Result (*MissingRepeatingAlgorithm)(int *array, int n);

typedef struct MethodCase {
    const char *name;
    MissingRepeatingAlgorithm algorithm;
} MethodCase;

typedef struct TestCase {
    const char *id;
    const int *input;
    int n;
    int expected_missing;
    int expected_repeating;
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

        if (tests[i].n > 0 && tests[i].input != NULL) {
            work = malloc((size_t) tests[i].n * sizeof(int));
            if (work == NULL) {
                printf("Memory allocation failed\n");
                return;
            }
            memcpy(work, tests[i].input,
                   (size_t) tests[i].n * sizeof(int));
        }
        actual = method->algorithm(
            tests[i].input == NULL ? NULL : work, tests[i].n);
        bool success = actual.valid == tests[i].expected_valid;

        if (success && actual.valid) {
            success = actual.value != NULL
                      && actual.value[0] == tests[i].expected_missing
                      && actual.value[1] == tests[i].expected_repeating;
        } else if (success) {
            success = actual.value == NULL;
        }
        if (success) {
            passed++;
            printf("PASS %s (%s)\n  [missing, repeating] = ", tests[i].id,
                   tests[i].description);
            print_array(actual.value, 2);
            printf("\n");
        } else {
            printf("FAIL %s (%s)\n", tests[i].id, tests[i].description);
            printf("  expected missing = %d, repeating = %d, valid = %s\n",
                   tests[i].expected_missing, tests[i].expected_repeating,
                   tests[i].expected_valid ? "true" : "false");
            printf("  actual   = ");
            print_array(actual.value, 2);
            printf(", valid = %s\n", actual.valid ? "true" : "false");
        }
        free(actual.value);
        free(work);
    }
    print_results(passed, test_count - passed, test_count);
}

static int run_randomised_tests(const MethodCase *methods, int method_count,
                                int iterations)
{
    unsigned int seed = 20270101U;
    int values[100];
    int original[100];

    print_separator();
    printf("Randomised Cross Checks\n");
    print_separator();
    for (int iteration = 1; iteration <= iterations; iteration++) {
        int n = 0;
        int missing = 0;
        int repeating = 0;
        int missing_index = 0;

        seed = seed * 1103515245U + 12345U;
        n = (int) (seed % 99U) + 2;
        for (int i = 0; i < n; i++) {
            values[i] = i + 1;
        }
        seed = seed * 1103515245U + 12345U;
        missing = (int) (seed % (unsigned int) n) + 1;
        seed = seed * 1103515245U + 12345U;
        repeating = (int) (seed % (unsigned int) n) + 1;
        if (repeating == missing) {
            repeating = repeating % n + 1;
        }
        missing_index = missing - 1;
        values[missing_index] = repeating;
        memcpy(original, values, sizeof(int) * (size_t) n);
        for (int m = 0; m < method_count; m++) {
            Result actual = methods[m].algorithm(values, n);

            if (!actual.valid || actual.value == NULL
                || actual.value[0] != missing
                || actual.value[1] != repeating
                || memcmp(values, original,
                          sizeof(int) * (size_t) n) != 0) {
                printf("FAILED: %s, iteration %d\n", methods[m].name,
                       iteration);
                print_array(values, n);
                printf(", expected missing=%d repeating=%d\n", missing,
                       repeating);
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

static const int case1[] = { 3, 1, 3 };
static const int case2[] = { 1, 2, 2, 4 };
static const int case3[] = { 4, 3, 6, 2, 1, 1 };
static const int case4[] = { 1, 1 };
static const int case5[] = { 2, 2 };
static const int case6[] = { 1, 2, 3, 4, 5, 5 };
static const int case7[] = { 2, 3, 4, 5, 6, 6 };
static const int case8[] = { 7, 5, 2, 2, 4, 6, 1 };
static const int bad_zero[] = { 0, 2, 2 };
static const int bad_large[] = { 1, 4, 2 };
static const int bad_negative[] = { 1, -2, 2 };
static const int empty[] = { 0 };

static const TestCase tests[] = {
    { "A1", case1, 3, 2, 3, true, "missing 2, repeating 3" },
    { "A2", case2, 4, 3, 2, true, "missing 3, repeating 2" },
    { "A3", case3, 6, 5, 1, true, "missing 5, repeating 1" },
    { "A4", case4, 2, 2, 1, true, "missing 2, repeating 1" },
    { "A5", case5, 2, 1, 2, true, "missing 1, repeating 2" },
    { "A6", case6, 6, 6, 5, true, "missing largest value" },
    { "A7", case7, 6, 1, 6, true, "missing smallest value" },
    { "A8", case8, 7, 3, 2, true, "unsorted mixed case" },
    { "E1", NULL, 3, 0, 0, false, "null array" },
    { "E2", case1, -1, 0, 0, false, "negative length" },
    { "E3", case1, 1, 0, 0, false, "length below two" },
    { "E4", bad_zero, 3, 0, 0, false, "value zero" },
    { "E5", bad_large, 3, 0, 0, false, "value above n" },
    { "E6", bad_negative, 3, 0, 0, false, "negative value" },
    { "E7", empty, 0, 0, 0, false, "zero length" },
};

/* **********************************************************************
 * Main Test Suite
 * **********************************************************************/

int main(void)
{
    static const MethodCase methods[] = {
        { "Frequency Array", missing_and_repeating_frequency_array },
        { "Array Marking", missing_and_repeating_array_marking },
        { "Two Equations", missing_and_repeating_two_equations },
        { "XOR", missing_and_repeating_xor },
    };
    int method_count = (int) (sizeof(methods) / sizeof(methods[0]));
    int test_count = (int) (sizeof(tests) / sizeof(tests[0]));

    printf("############# MISSING AND REPEATING #####################\n\n");
    for (int i = 0; i < method_count; i++) {
        run_tests(&methods[i], tests, test_count);
    }
    return run_randomised_tests(methods, method_count, 5000);
}
