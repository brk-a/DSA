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
 * A non-NULL array with n >= 0 is valid. n == 0 reverses nothing and is
 * still a successful call.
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

static void swap_xor(int *first, int *second)
{
    /*
     * XOR swap collapses to zero when both pointers are the same, so the
     * aliasing case must be skipped.
     */
    if (first != second) {
        *first ^= *second;
        *second ^= *first;
        *first ^= *second;
    }
}

/* **********************************************************************
 * Algorithms
 * **********************************************************************/

/*
 * Copies the array backwards into a temporary buffer, then writes the
 * buffer back. Uses O(n) extra space.
 *
 * Time complexity: O(n)
 * Space complexity: O(n)
 */
Result reverse_array_aux_array(int *array, int n)
{
    int *temporary = NULL;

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
        temporary[i] = array[n - i - 1];
    }
    for (int i = 0; i < n; i++) {
        array[i] = temporary[i];
    }
    free(temporary);
    return valid_result(array);
}

/*
 * Moves two indexes inward, swapping as it goes.
 *
 * Time complexity: O(n)
 * Space complexity: O(1)
 */
Result reverse_array_two_pointers(int *array, int n)
{
    int left = 0;
    int right = n - 1;

    if (!valid_input(array, n)) {
        return invalid_result();
    }
    while (left < right) {
        swap(&array[left], &array[right]);
        left++;
        right--;
    }
    return valid_result(array);
}

/*
 * Uses one index and its mirror n - i - 1. Only the first half is
 * visited, so the middle element of an odd-length array is skipped.
 *
 * Time complexity: O(n)
 * Space complexity: O(1)
 */
Result reverse_array_one_pointer(int *array, int n)
{
    if (!valid_input(array, n)) {
        return invalid_result();
    }
    for (int i = 0; i < n / 2; i++) {
        int temporary = array[i];

        array[i] = array[n - i - 1];
        array[n - i - 1] = temporary;
    }
    return valid_result(array);
}

/*
 * Same traversal as two pointers, but swaps with XOR instead of a
 * temporary variable. The aliasing guard keeps equal-value and
 * same-index swaps safe.
 *
 * Time complexity: O(n)
 * Space complexity: O(1)
 */
Result reverse_array_bit_manipulation(int *array, int n)
{
    int left = 0;
    int right = n - 1;

    if (!valid_input(array, n)) {
        return invalid_result();
    }
    while (left < right) {
        swap_xor(&array[left], &array[right]);
        left++;
        right--;
    }
    return valid_result(array);
}

/* **********************************************************************
 * Test Harness
 * **********************************************************************/

typedef Result (*ReverseAlgorithm)(int *array, int n);

typedef struct MethodCase {
    const char *name;
    ReverseAlgorithm algorithm;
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

static int run_randomised_tests(const MethodCase *methods, int method_count,
                                int iterations)
{
    unsigned int seed = 20261220U;
    int values[32];
    int expected[32];

    print_separator();
    printf("Randomised Cross Checks\n");
    print_separator();
    for (int iteration = 1; iteration <= iterations; iteration++) {
        int n = 0;

        seed = seed * 1103515245U + 12345U;
        n = (int) (seed % 31U);
        for (int i = 0; i < n; i++) {
            seed = seed * 1103515245U + 12345U;
            values[i] = (int) (seed % 21U) - 10;
        }
        for (int i = 0; i < n; i++) {
            expected[i] = values[n - i - 1];
        }
        for (int m = 0; m < method_count; m++) {
            int work[32];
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

static const int odd[] = { 1, 2, 3, 4, 5 };
static const int odd_out[] = { 5, 4, 3, 2, 1 };
static const int even[] = { 1, 2, 3, 4 };
static const int even_out[] = { 4, 3, 2, 1 };
static const int single[] = { 7 };
static const int pair[] = { 1, 2 };
static const int pair_out[] = { 2, 1 };
static const int duplicates[] = { 3, 3, 3, 3 };
static const int negatives[] = { -1, -2, -3, -4 };
static const int negatives_out[] = { -4, -3, -2, -1 };
static const int extremes[] = { INT_MIN, 0, INT_MAX };
static const int extremes_out[] = { INT_MAX, 0, INT_MIN };
static const int empty[] = { 0 };

static const TestCase tests[] = {
    { "A1", odd, 5, odd_out, true, "odd length" },
    { "A2", even, 4, even_out, true, "even length" },
    { "A3", single, 1, single, true, "single element" },
    { "A4", pair, 2, pair_out, true, "two elements" },
    { "A5", duplicates, 4, duplicates, true, "all equal values" },
    { "A6", negatives, 4, negatives_out, true, "all negative" },
    { "A7", extremes, 3, extremes_out, true, "INT_MIN and INT_MAX" },
    { "A8", empty, 0, empty, true, "zero length" },
    { "E1", NULL, 3, NULL, false, "null with positive n" },
    { "E2", NULL, 0, NULL, false, "null with zero n" },
    { "E3", odd, -1, NULL, false, "negative length" },
};

/* **********************************************************************
 * Main Test Suite
 * **********************************************************************/

int main(void)
{
    static const MethodCase methods[] = {
        { "Auxiliary Array", reverse_array_aux_array },
        { "Two Pointers", reverse_array_two_pointers },
        { "One Pointer", reverse_array_one_pointer },
        { "Bit Manipulation", reverse_array_bit_manipulation },
    };
    int method_count = (int) (sizeof(methods) / sizeof(methods[0]));
    int test_count = (int) (sizeof(tests) / sizeof(tests[0]));

    printf("###################### REVERSE ARRAY #####################\n\n");
    for (int i = 0; i < method_count; i++) {
        run_tests(&methods[i], tests, test_count);
    }
    return run_randomised_tests(methods, method_count, 5000);
}
