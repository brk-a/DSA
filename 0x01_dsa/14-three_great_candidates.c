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
 * At least three elements are required to form a triplet.
 */
static bool valid_input(const int *array, int n)
{
    return array != NULL && n >= 3;
}

static int compare(const void *first, const void *second)
{
    int left = *(const int *) first;
    int right = *(const int *) second;

    return (left > right) - (left < right);
}

static long long product_of(const int *array, int first, int second,
                            int third)
{
    return (long long) array[first] * array[second] * array[third];
}

/* **********************************************************************
 * Algorithms
 * **********************************************************************/

/*
 * Checks every triplet with three nested loops.
 *
 * Time complexity: O(n^3)
 * Space complexity: O(1)
 */
Result three_great_candidates_three_loops(const int *array, int n)
{
    long long best = 0;
    bool found = false;

    if (!valid_input(array, n)) {
        return invalid_result();
    }
    for (int i = 0; i < n - 2; i++) {
        for (int j = i + 1; j < n - 1; j++) {
            for (int k = j + 1; k < n; k++) {
                long long product = product_of(array, i, j, k);

                if (!found || product > best) {
                    best = product;
                    found = true;
                }
            }
        }
    }
    return found ? valid_result(best) : invalid_result();
}

/*
 * Sorts a copy ascending. The maximum product is either the three
 * largest values, or the largest value times the two smallest
 * (two negatives make a positive). The caller's array is untouched.
 *
 * Time complexity: O(n log n)
 * Space complexity: O(n)
 */
Result three_great_candidates_sorting(const int *array, int n)
{
    int *sorted = NULL;
    long long largest_triple = 0;
    long long mixed_triple = 0;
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
    largest_triple = (long long) sorted[n - 1] * sorted[n - 2] * sorted[n - 3];
    mixed_triple = (long long) sorted[n - 1] * sorted[0] * sorted[1];
    result = valid_result(largest_triple > mixed_triple
                              ? largest_triple
                              : mixed_triple);
    free(sorted);
    return result;
}

/*
 * Tracks the three largest and two smallest values in one pass, then
 * compares the same two candidate products as the sorting method.
 *
 * Time complexity: O(n)
 * Space complexity: O(1)
 */
Result three_great_candidates_greedy_algo(const int *array, int n)
{
    int first = INT_MIN;
    int second = INT_MIN;
    int third = INT_MIN;
    int smallest = INT_MAX;
    int second_smallest = INT_MAX;
    long long largest_triple = 0;
    long long mixed_triple = 0;

    if (!valid_input(array, n)) {
        return invalid_result();
    }
    for (int i = 0; i < n; i++) {
        int value = array[i];

        if (value > first) {
            third = second;
            second = first;
            first = value;
        } else if (value > second) {
            third = second;
            second = value;
        } else if (value > third) {
            third = value;
        }
        if (value < smallest) {
            second_smallest = smallest;
            smallest = value;
        } else if (value < second_smallest) {
            second_smallest = value;
        }
    }
    largest_triple = (long long) first * second * third;
    mixed_triple = (long long) first * smallest * second_smallest;
    return valid_result(largest_triple > mixed_triple
                            ? largest_triple
                            : mixed_triple);
}

/* **********************************************************************
 * Test Harness
 * **********************************************************************/

typedef Result (*TripleAlgorithm)(const int *array, int n);

typedef struct MethodCase {
    const char *name;
    TripleAlgorithm algorithm;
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
            printf("  max product = %lld, valid = %s\n", actual.value,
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

static int run_randomised_tests(const MethodCase *methods, int method_count,
                                int iterations)
{
    unsigned int seed = 20261223U;
    int values[16];
    int backup[16];

    print_separator();
    printf("Randomised Cross Checks\n");
    print_separator();
    for (int iteration = 1; iteration <= iterations; iteration++) {
        int n = 0;
        Result expected;

        seed = seed * 1103515245U + 12345U;
        n = (int) (seed % 13U);
        for (int i = 0; i < n; i++) {
            seed = seed * 1103515245U + 12345U;
            values[i] = (int) (seed % 41U) - 20;
        }
        memcpy(backup, values, sizeof(int) * (size_t) n);
        expected = three_great_candidates_three_loops(values, n);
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

static const int three[] = { 1, 2, 3 };
static const int ascending[] = { 1, 2, 3, 4 };
static const int all_negative[] = { -1, -2, -3, -4 };
static const int two_negatives[] = { -10, -10, 1, 3, 2 };
static const int mixed[] = { -5, -4, 1, 2, 3 };
static const int zeros[] = { 0, 0, 0, 0 };
static const int zero_and_negatives[] = { 0, -1, 2, 3 };
static const int duplicates[] = { 5, 5, 5, 5 };
static const int extremes[] = { INT_MIN, INT_MIN, 1 };
static const int large[] = { 1000000, 1000000, 1000000 };
static const int pair[] = { 1, 2 };
static const int single[] = { 7 };
static const int empty[] = { 0 };

static const TestCase tests[] = {
    { "A1", three, 3, 6, true, "exactly three values" },
    { "A2", ascending, 4, 24, true, "three largest win" },
    { "A3", all_negative, 4, -6, true, "all negative, least negative triple" },
    { "A4", two_negatives, 5, 300, true, "two negatives beat the top three" },
    { "A5", mixed, 5, 60, true, "two negatives with the largest positive" },
    { "A6", zeros, 4, 0, true, "all zeros" },
    { "A7", zero_and_negatives, 4, 0, true, "zero beats a negative triple" },
    { "A8", duplicates, 4, 125, true, "equal values" },
    { "A9", extremes, 3, 4611686018427387904LL, true, "INT_MIN squared" },
    { "A10", large, 3, 1000000000000000000LL, true, "64-bit product" },
    { "N1", pair, 2, 0, false, "only two elements" },
    { "N2", single, 1, 0, false, "one element" },
    { "N3", empty, 0, 0, false, "zero length" },
    { "E1", NULL, 3, 0, false, "null array" },
    { "E2", ascending, -1, 0, false, "negative length" },
};

/* **********************************************************************
 * Main Test Suite
 * **********************************************************************/

int main(void)
{
    static const MethodCase methods[] = {
        { "Three Loops", three_great_candidates_three_loops },
        { "Sorting", three_great_candidates_sorting },
        { "Greedy", three_great_candidates_greedy_algo },
    };
    int method_count = (int) (sizeof(methods) / sizeof(methods[0]));
    int test_count = (int) (sizeof(tests) / sizeof(tests[0]));

    printf("################# THREE GREAT CANDIDATES #################\n\n");
    for (int i = 0; i < method_count; i++) {
        run_tests(&methods[i], tests, test_count);
    }
    return run_randomised_tests(methods, method_count, 5000);
}
