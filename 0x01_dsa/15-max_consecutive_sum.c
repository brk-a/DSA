#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* **********************************************************************
 * Result
 * **********************************************************************/

typedef struct Result {
    long long value;
    bool valid;
} Result;

static Result invalid_result(void)
{
    return (Result){ .value = 0, .valid = false };
}

static Result valid_result(long long value)
{
    return (Result){ .value = value, .valid = true };
}

/*
 * A contiguous subarray needs at least one element.
 */
static bool valid_input(const int *array, int n)
{
    return array != NULL && n > 0;
}

/*
 * Branchless maximum: if first < second, the mask is all ones and the
 * expression selects second; otherwise the mask is zero and it keeps
 * first. This is the bit-manipulation building block used below.
 */
static long long max_bitwise(long long first, long long second)
{
    long long mask = -(long long) (first < second);

    return first ^ ((first ^ second) & mask);
}

/* **********************************************************************
 * Algorithms
 * **********************************************************************/

/*
 * Kadane's algorithm: the best subarray ending at i either extends the
 * best subarray ending at i - 1 or starts fresh at i.
 *
 * Time complexity: O(n)
 * Space complexity: O(1)
 */
Result max_consecutive_sum_traversal(const int *array, int n)
{
    long long best = 0;
    long long ending = 0;

    if (!valid_input(array, n)) {
        return invalid_result();
    }
    best = array[0];
    ending = array[0];
    for (int i = 1; i < n; i++) {
        long long extended = ending + array[i];

        if (array[i] > extended) {
            ending = array[i];
        } else {
            ending = extended;
        }
        if (ending > best) {
            best = ending;
        }
    }
    return valid_result(best);
}

/*
 * Same recurrence as the traversal version, but both maximum decisions
 * use the branchless bitwise max. Produces identical results.
 *
 * Time complexity: O(n)
 * Space complexity: O(1)
 */
Result max_consecutive_sum_bit_manipulation(const int *array, int n)
{
    long long best = 0;
    long long ending = 0;

    if (!valid_input(array, n)) {
        return invalid_result();
    }
    best = array[0];
    ending = array[0];
    for (int i = 1; i < n; i++) {
        long long extended = ending + array[i];

        ending = max_bitwise(array[i], extended);
        best = max_bitwise(best, ending);
    }
    return valid_result(best);
}

/* **********************************************************************
 * Test Harness
 * **********************************************************************/

typedef Result (*ConsecutiveAlgorithm)(const int *array, int n);

typedef struct MethodCase {
    const char *name;
    ConsecutiveAlgorithm algorithm;
} MethodCase;

typedef struct TestCase {
    const char *id;
    const int *array;
    int n;
    long long expected;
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
            printf("  max sum = %lld, valid = %s\n", actual.value,
                   actual.valid ? "true" : "false");
        } else {
            printf("FAIL %s (%s)\n", tests[i].id, tests[i].description);
            printf("  expected = %lld, valid = %s\n", tests[i].expected,
                   tests[i].expected_valid ? "true" : "false");
            printf("  actual   = %lld, valid = %s\n", actual.value,
                   actual.valid ? "true" : "false");
        }
    }
    print_results(passed, test_count - passed, test_count);
}

static Result reference_max_sum(const int *array, int n)
{
    long long best = 0;
    bool found = false;

    for (int start = 0; start < n; start++) {
        long long sum = 0;

        for (int end = start; end < n; end++) {
            sum += array[end];
            if (!found || sum > best) {
                best = sum;
                found = true;
            }
        }
    }
    return found ? valid_result(best) : invalid_result();
}

static int run_randomised_tests(const MethodCase *methods, int method_count,
                                int iterations)
{
    unsigned int seed = 20261224U;
    int values[32];

    print_separator();
    printf("Randomised Cross Checks\n");
    print_separator();
    for (int iteration = 1; iteration <= iterations; iteration++) {
        int n = 0;
        Result expected;

        seed = seed * 1103515245U + 12345U;
        n = (int) (seed % 30U) + 1;
        for (int i = 0; i < n; i++) {
            seed = seed * 1103515245U + 12345U;
            values[i] = (int) (seed % 201U) - 100;
        }
        expected = reference_max_sum(values, n);
        for (int m = 0; m < method_count; m++) {
            Result actual = methods[m].algorithm(values, n);

            if (actual.valid != expected.valid
                || (actual.valid && actual.value != expected.value)) {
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

static const int classic[] = { -2, 1, -3, 4, -1, 2, 1, -5, 4 };
static const int all_positive[] = { 1, 2, 3, 4 };
static const int all_negative[] = { -8, -3, -6, -2, -5, -4 };
static const int mixed[] = { 5, -9, 6, -2, 3 };
static const int zeros[] = { 0, 0, 0 };
static const int single_positive[] = { 7 };
static const int single_negative[] = { -7 };
static const int alternating[] = { -1, 2, -1, 2, -1 };
static const int drop_then_rise[] = { -5, -2, -8, 10 };
static const int extremes[] = { INT_MIN, INT_MAX, INT_MIN };
static const int empty[] = { 0 };

static const TestCase tests[] = {
    { "A1", classic, 9, 6, true, "classic mixed array" },
    { "A2", all_positive, 4, 10, true, "all positive" },
    { "A3", all_negative, 6, -2, true, "all negative, largest single value" },
    { "A4", mixed, 5, 7, true, "mixed signs" },
    { "A5", zeros, 3, 0, true, "all zeros" },
    { "A6", single_positive, 1, 7, true, "single positive" },
    { "A7", single_negative, 1, -7, true, "single negative" },
    { "A8", alternating, 5, 3, true, "alternating values" },
    { "A9", drop_then_rise, 4, 10, true, "negative prefix then positive" },
    { "A10", extremes, 3, INT_MAX, true, "INT_MIN and INT_MAX" },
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
        { "Traversal", max_consecutive_sum_traversal },
        { "Bit Manipulation", max_consecutive_sum_bit_manipulation },
    };
    int method_count = (int) (sizeof(methods) / sizeof(methods[0]));
    int test_count = (int) (sizeof(tests) / sizeof(tests[0]));

    printf("################## MAX CONSECUTIVE SUM ###################\n\n");
    for (int i = 0; i < method_count; i++) {
        run_tests(&methods[i], tests, test_count);
    }
    return run_randomised_tests(methods, method_count, 5000);
}
