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
 * Valid input needs a non-NULL array and n >= 0. k must be positive:
 * k == 0 would make the loop step zero and never terminate.
 */
static bool valid_input(const int *array, int n, int k)
{
    return array != NULL && n >= 0 && k > 0;
}

/* **********************************************************************
 * Algorithm
 * **********************************************************************/

/*
 * Walks the array in blocks of k and reverses each block in place.
 * The final block may be shorter than k and is reversed as-is.
 *
 * Time complexity: O(n)
 * Space complexity: O(1)
 */
Result reverse_array_in_groups_fixed_size(int *array, int n, int k)
{
    if (!valid_input(array, n, k)) {
        return invalid_result();
    }
    for (int start = 0; start < n; start += k) {
        int left = start;
        int right = start + k - 1;

        if (right >= n) {
            right = n - 1;
        }
        while (left < right) {
            int temporary = array[left];

            array[left] = array[right];
            array[right] = temporary;
            left++;
            right--;
        }
    }
    return valid_result(array);
}

/* **********************************************************************
 * Test Harness
 * **********************************************************************/

typedef Result (*GroupReverseAlgorithm)(int *array, int n, int k);

typedef struct MethodCase {
    const char *name;
    GroupReverseAlgorithm algorithm;
} MethodCase;

typedef struct TestCase {
    const char *id;
    const int *input;
    int n;
    int k;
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
            tests[i].input == NULL ? NULL : work, n, tests[i].k);
        success = actual.valid == tests[i].expected_valid;
        if (success && actual.valid) {
            success = actual.value == work
                      && arrays_equal(work, tests[i].expected, n);
        } else if (success) {
            success = actual.value == NULL;
        }
        if (success) {
            passed++;
            printf("PASS %s (%s, k = %d)\n  result = ", tests[i].id,
                   tests[i].description, tests[i].k);
            print_array(work, n);
            printf("\n");
        } else {
            printf("FAIL %s (%s, k = %d)\n  expected = ", tests[i].id,
                   tests[i].description, tests[i].k);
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

/* Reference oracle: copy, then reverse each block independently. */
static void reference_reverse_groups(const int *source, int *target, int n,
                                     int k)
{
    memcpy(target, source, sizeof(int) * (size_t) n);
    for (int start = 0; start < n; start += k) {
        int left = start;
        int right = start + k - 1;

        if (right >= n) {
            right = n - 1;
        }
        while (left < right) {
            int temporary = target[left];

            target[left] = target[right];
            target[right] = temporary;
            left++;
            right--;
        }
    }
}

static int run_randomised_tests(const MethodCase *methods, int method_count,
                                int iterations)
{
    unsigned int seed = 20261221U;
    int values[40];
    int expected[40];

    print_separator();
    printf("Randomised Cross Checks\n");
    print_separator();
    for (int iteration = 1; iteration <= iterations; iteration++) {
        int n = 0;
        int k = 0;

        seed = seed * 1103515245U + 12345U;
        n = (int) (seed % 40U);
        seed = seed * 1103515245U + 12345U;
        k = (int) (seed % 10U) + 1;
        for (int i = 0; i < n; i++) {
            seed = seed * 1103515245U + 12345U;
            values[i] = (int) (seed % 21U) - 10;
        }
        reference_reverse_groups(values, expected, n, k);
        for (int m = 0; m < method_count; m++) {
            int work[40];
            Result actual;

            memcpy(work, values, sizeof(int) * (size_t) n);
            actual = methods[m].algorithm(work, n, k);
            if (!actual.valid || actual.value != work
                || !arrays_equal(work, expected, n)) {
                printf("FAILED: %s, iteration %d\n", methods[m].name,
                       iteration);
                print_array(values, n);
                printf(", k = %d\n", k);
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

static const int odd[] = { 1, 2, 3, 4, 5, 6, 7, 8 };
static const int odd_k3[] = { 3, 2, 1, 6, 5, 4, 8, 7 };
static const int even[] = { 1, 2, 3, 4, 5, 6 };
static const int even_k2[] = { 2, 1, 4, 3, 6, 5 };
static const int exact[] = { 1, 2, 3, 4 };
static const int exact_out[] = { 4, 3, 2, 1 };
static const int k_larger[] = { 1, 2, 3, 4, 5 };
static const int k_larger_out[] = { 5, 4, 3, 2, 1 };
static const int k_one[] = { 1, 2, 3, 4, 5 };
static const int duplicates[] = { 3, 3, 3, 3, 3, 3 };
static const int negatives[] = { -1, -2, -3, -4, -5 };
static const int negatives_out[] = { -2, -1, -4, -3, -5 };
static const int extremes[] = { INT_MIN, 0, INT_MAX };
static const int extremes_out[] = { INT_MAX, 0, INT_MIN };
static const int single[] = { 7 };
static const int empty[] = { 0 };

static const TestCase tests[] = {
    { "A1", odd, 8, 3, odd_k3, true, "partial final group" },
    { "A2", even, 6, 2, even_k2, true, "even groups" },
    { "A3", exact, 4, 4, exact_out, true, "k equals n" },
    { "A4", k_larger, 5, 9, k_larger_out, true, "k larger than n" },
    { "A5", k_one, 5, 1, k_one, true, "k = 1 changes nothing" },
    { "A6", duplicates, 6, 3, duplicates, true, "all equal values" },
    { "A7", negatives, 5, 2, negatives_out, true, "negative values" },
    { "A8", extremes, 3, 3, extremes_out, true, "INT_MIN and INT_MAX" },
    { "A9", single, 1, 5, single, true, "single element" },
    { "A10", empty, 0, 3, empty, true, "zero length" },
    { "E1", NULL, 3, 2, NULL, false, "null with positive n" },
    { "E2", NULL, 0, 2, NULL, false, "null with zero n" },
    { "E3", odd, -1, 2, NULL, false, "negative length" },
    { "E4", odd, 8, 0, NULL, false, "k = 0 would loop forever" },
    { "E5", odd, 8, -2, NULL, false, "negative k" },
};

/* **********************************************************************
 * Main Test Suite
 * **********************************************************************/

int main(void)
{
    static const MethodCase methods[] = {
        { "Fixed Size Groups", reverse_array_in_groups_fixed_size },
    };
    int method_count = (int) (sizeof(methods) / sizeof(methods[0]));
    int test_count = (int) (sizeof(tests) / sizeof(tests[0]));

    printf("############# REVERSE ARRAY IN GROUPS OF K ################\n\n");
    for (int i = 0; i < method_count; i++) {
        run_tests(&methods[i], tests, test_count);
    }
    return run_randomised_tests(methods, method_count, 5000);
}
