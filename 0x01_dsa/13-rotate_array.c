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
 * A non-NULL array with n >= 0 is valid. d may be any integer: negative
 * values rotate right, and values beyond n wrap around.
 */
static bool valid_input(const int *array, int n)
{
    return array != NULL && n >= 0;
}

static int normalise_shift(int d, int n)
{
    if (n == 0) {
        return 0;
    }
    d %= n;
    if (d < 0) {
        d += n;
    }
    return d;
}

static void reverse(int *array, int start, int end)
{
    while (start < end) {
        int temporary = array[start];

        array[start] = array[end];
        array[end] = temporary;
        start++;
        end--;
    }
}

static int gcd(int first, int second)
{
    while (second != 0) {
        int remainder = first % second;

        first = second;
        second = remainder;
    }
    return first;
}

/* **********************************************************************
 * Algorithms
 * **********************************************************************/

/*
 * Rotates left one position at a time, d times.
 *
 * Time complexity: O(n * d)
 * Space complexity: O(1)
 */
Result rotate_array_individual_elem_swap(int *array, int n, int d)
{
    if (!valid_input(array, n)) {
        return invalid_result();
    }
    d = normalise_shift(d, n);
    for (int i = 0; i < d; i++) {
        int first = array[0];

        for (int j = 0; j < n - 1; j++) {
            array[j] = array[j + 1];
        }
        array[n - 1] = first;
    }
    return valid_result(array);
}

/*
 * Copies the rotated order into a temporary buffer, then writes back.
 *
 * Time complexity: O(n)
 * Space complexity: O(n)
 */
Result rotate_array_temporary_array(int *array, int n, int d)
{
    int *temporary = NULL;

    if (!valid_input(array, n)) {
        return invalid_result();
    }
    d = normalise_shift(d, n);
    if (n == 0 || d == 0) {
        return valid_result(array);
    }
    temporary = malloc((size_t) n * sizeof(int));
    if (temporary == NULL) {
        return invalid_result();
    }
    for (int i = 0; i < n - d; i++) {
        temporary[i] = array[d + i];
    }
    for (int i = 0; i < d; i++) {
        temporary[n - d + i] = array[i];
    }
    for (int i = 0; i < n; i++) {
        array[i] = temporary[i];
    }
    free(temporary);
    return valid_result(array);
}

/*
 * Reverses the first d elements, then the rest, then the whole array.
 *
 * Time complexity: O(n)
 * Space complexity: O(1)
 */
Result rotate_array_reversal_algo(int *array, int n, int d)
{
    if (!valid_input(array, n)) {
        return invalid_result();
    }
    d = normalise_shift(d, n);
    reverse(array, 0, d - 1);
    reverse(array, d, n - 1);
    reverse(array, 0, n - 1);
    return valid_result(array);
}

/*
 * Moves elements along cycles of length n / gcd(n, d). There are
 * gcd(n, d) independent cycles, each covering every step of d.
 *
 * Time complexity: O(n)
 * Space complexity: O(1)
 */
Result rotate_array_juggling_algo(int *array, int n, int d)
{
    int cycles = 0;

    if (!valid_input(array, n)) {
        return invalid_result();
    }
    d = normalise_shift(d, n);
    if (n == 0 || d == 0) {
        return valid_result(array);
    }
    cycles = gcd(n, d);
    for (int i = 0; i < cycles; i++) {
        int temporary = array[i];
        int current = i;
        int next = 0;

        do {
            next = (current + d) % n;
            if (next == i) {
                break;
            }
            array[current] = array[next];
            current = next;
        } while (1);
        array[current] = temporary;
    }
    return valid_result(array);
}

/* **********************************************************************
 * Test Harness
 * **********************************************************************/

typedef Result (*RotateAlgorithm)(int *array, int n, int d);

typedef struct MethodCase {
    const char *name;
    RotateAlgorithm algorithm;
} MethodCase;

typedef struct TestCase {
    const char *id;
    const int *input;
    int n;
    int d;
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
            tests[i].input == NULL ? NULL : work, n, tests[i].d);
        success = actual.valid == tests[i].expected_valid;
        if (success && actual.valid) {
            success = actual.value == work
                      && arrays_equal(work, tests[i].expected, n);
        } else if (success) {
            success = actual.value == NULL;
        }
        if (success) {
            passed++;
            printf("PASS %s (%s, d = %d)\n  result = ", tests[i].id,
                   tests[i].description, tests[i].d);
            print_array(work, n);
            printf("\n");
        } else {
            printf("FAIL %s (%s, d = %d)\n  expected = ", tests[i].id,
                   tests[i].description, tests[i].d);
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

/*
 * Reference: output[i] = input[(i + d) mod n] for a left rotation by d,
 * with d normalised into [0, n) first.
 */
static void reference_rotate(const int *source, int *target, int n, int d)
{
    d = normalise_shift(d, n);
    for (int i = 0; i < n; i++) {
        target[i] = source[(i + d) % n];
    }
}

static int run_randomised_tests(const MethodCase *methods, int method_count,
                                int iterations)
{
    unsigned int seed = 20261222U;
    int values[40];
    int expected[40];

    print_separator();
    printf("Randomised Cross Checks\n");
    print_separator();
    for (int iteration = 1; iteration <= iterations; iteration++) {
        int n = 0;
        int d = 0;

        seed = seed * 1103515245U + 12345U;
        n = (int) (seed % 40U);
        seed = seed * 1103515245U + 12345U;
        d = (int) (seed % 201U) - 100;
        for (int i = 0; i < n; i++) {
            seed = seed * 1103515245U + 12345U;
            values[i] = (int) (seed % 21U) - 10;
        }
        reference_rotate(values, expected, n, d);
        for (int m = 0; m < method_count; m++) {
            int work[40];
            Result actual;

            memcpy(work, values, sizeof(int) * (size_t) n);
            actual = methods[m].algorithm(work, n, d);
            if (!actual.valid || actual.value != work
                || !arrays_equal(work, expected, n)) {
                printf("FAILED: %s, iteration %d\n", methods[m].name,
                       iteration);
                print_array(values, n);
                printf(", d = %d\n", d);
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

static const int base[] = { 1, 2, 3, 4, 5, 6, 7 };
static const int base_k2[] = { 3, 4, 5, 6, 7, 1, 2 };
static const int base_k3[] = { 4, 5, 6, 7, 1, 2, 3 };
static const int base_k7[] = { 1, 2, 3, 4, 5, 6, 7 };
static const int base_k0[] = { 1, 2, 3, 4, 5, 6, 7 };
static const int base_km2[] = { 6, 7, 1, 2, 3, 4, 5 };
static const int base_k4[] = { 5, 6, 7, 1, 2, 3, 4 };
static const int duplicates[] = { 3, 3, 3, 3 };
static const int duplicates_out[] = { 3, 3, 3, 3 };
static const int negatives[] = { -1, -2, -3, -4, -5 };
static const int negatives_out[] = { -3, -4, -5, -1, -2 };
static const int extremes[] = { INT_MIN, 0, INT_MAX, 1 };
static const int extremes_out[] = { 0, INT_MAX, 1, INT_MIN };
static const int single[] = { 7 };
static const int empty[] = { 0 };

static const TestCase tests[] = {
    { "A1", base, 7, 2, base_k2, true, "left by 2" },
    { "A2", base, 7, 3, base_k3, true, "left by 3" },
    { "A3", base, 7, 7, base_k7, true, "d equals n" },
    { "A4", base, 7, 0, base_k0, true, "d = 0 changes nothing" },
    { "A5", base, 7, 10, base_k3, true, "d greater than n wraps" },
    { "A6", base, 7, -2, base_km2, true, "negative d rotates right" },
    { "A7", base, 7, -10, base_k4, true, "large negative d wraps" },
    { "A8", duplicates, 4, 2, duplicates_out, true, "all equal" },
    { "A9", negatives, 5, 2, negatives_out, true, "negative values" },
    { "A10", extremes, 4, 1, extremes_out, true, "INT_MIN and INT_MAX" },
    { "A11", single, 1, 5, single, true, "single element" },
    { "A12", empty, 0, 3, empty, true, "zero length" },
    { "E1", NULL, 3, 1, NULL, false, "null with positive n" },
    { "E2", NULL, 0, 1, NULL, false, "null with zero n" },
    { "E3", base, -1, 1, NULL, false, "negative length" },
};

/* **********************************************************************
 * Main Test Suite
 * **********************************************************************/

int main(void)
{
    static const MethodCase methods[] = {
        { "Individual Swaps", rotate_array_individual_elem_swap },
        { "Temporary Array", rotate_array_temporary_array },
        { "Reversal", rotate_array_reversal_algo },
        { "Juggling", rotate_array_juggling_algo },
    };
    int method_count = (int) (sizeof(methods) / sizeof(methods[0]));
    int test_count = (int) (sizeof(tests) / sizeof(tests[0]));

    printf("###################### ROTATE ARRAY ######################\n\n");
    for (int i = 0; i < method_count; i++) {
        run_tests(&methods[i], tests, test_count);
    }
    return run_randomised_tests(methods, method_count, 5000);
}
