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
 * A non-NULL array with n >= 0 is valid. n == 0 is already in the only
 * possible alternating form.
 */
static bool valid_input(const int *array, int n)
{
    return array != NULL && n >= 0;
}

/* **********************************************************************
 * Algorithm
 * **********************************************************************/

/*
 * Splits the input into non-negative and negative values, preserving
 * their relative order. It then emits one non-negative, one negative,
 * and so on, starting with a non-negative value. Any leftover values
 * are appended in their original relative order.
 *
 * Zero counts as non-negative, matching the input's >= 0 test.
 *
 * Time complexity: O(n)
 * Space complexity: O(n)
 */
Result alternate_positive_negative(int *array, int n)
{
    int *non_negative = NULL;
    int *negative = NULL;
    int non_negative_count = 0;
    int negative_count = 0;
    int non_negative_index = 0;
    int negative_index = 0;
    int write = 0;

    if (!valid_input(array, n)) {
        return invalid_result();
    }
    if (n == 0) {
        return valid_result(array);
    }
    non_negative = malloc((size_t) n * sizeof(int));
    negative = malloc((size_t) n * sizeof(int));
    if (non_negative == NULL || negative == NULL) {
        free(non_negative);
        free(negative);
        return invalid_result();
    }
    for (int i = 0; i < n; i++) {
        if (array[i] >= 0) {
            non_negative[non_negative_count] = array[i];
            non_negative_count++;
        } else {
            negative[negative_count] = array[i];
            negative_count++;
        }
    }
    while (non_negative_index < non_negative_count
           && negative_index < negative_count) {
        if (write % 2 == 0) {
            array[write] = non_negative[non_negative_index];
            non_negative_index++;
        } else {
            array[write] = negative[negative_index];
            negative_index++;
        }
        write++;
    }
    while (non_negative_index < non_negative_count) {
        array[write] = non_negative[non_negative_index];
        non_negative_index++;
        write++;
    }
    while (negative_index < negative_count) {
        array[write] = negative[negative_index];
        negative_index++;
        write++;
    }
    free(non_negative);
    free(negative);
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
    if (values == NULL) {
        n = 0;
    }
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
                      && arrays_equal(work, tests[i].expected,
                                      tests[i].n)
                      && same_multiset(work, tests[i].input,
                                       tests[i].n);
        } else if (success) {
            success = actual.value == NULL;
        }
        if (success) {
            passed++;
            printf("PASS %s (%s)\n  result = ", tests[i].id,
                   tests[i].description);
            print_array(work, tests[i].n);
            printf("\n");
        } else {
            printf("FAIL %s (%s)\n  expected = ", tests[i].id,
                   tests[i].description);
            print_array(tests[i].expected, tests[i].n);
            printf(", valid = %s\n  actual   = ",
                   tests[i].expected_valid ? "true" : "false");
            print_array(work, tests[i].n);
            printf(", valid = %s\n", actual.valid ? "true" : "false");
        }
        free(work);
    }
    print_results(passed, test_count - passed, test_count);
}

static Result reference_alternate(const int *source, int n, int *target)
{
    int *positive = NULL;
    int *negative = NULL;
    int positive_count = 0;
    int negative_count = 0;
    int p = 0;
    int q = 0;
    int write = 0;

    if (n == 0) {
        return valid_result(target);
    }
    positive = malloc((size_t) n * sizeof(int));
    negative = malloc((size_t) n * sizeof(int));
    if (positive == NULL || negative == NULL) {
        free(positive);
        free(negative);
        return invalid_result();
    }
    for (int i = 0; i < n; i++) {
        if (source[i] >= 0) {
            positive[positive_count] = source[i];
            positive_count++;
        } else {
            negative[negative_count] = source[i];
            negative_count++;
        }
    }
    while (p < positive_count && q < negative_count) {
        target[write] = (write % 2 == 0) ? positive[p] : negative[q];
        if (write % 2 == 0) {
            p++;
        } else {
            q++;
        }
        write++;
    }
    while (p < positive_count) {
        target[write] = positive[p];
        p++;
        write++;
    }
    while (q < negative_count) {
        target[write] = negative[q];
        q++;
        write++;
    }
    free(positive);
    free(negative);
    return valid_result(target);
}

static int run_randomised_tests(const MethodCase *method, int iterations)
{
    unsigned int seed = 20261231U;
    int values[50];
    int expected[50];

    print_separator();
    printf("Randomised Cross Checks\n");
    print_separator();
    for (int iteration = 1; iteration <= iterations; iteration++) {
        int n = 0;
        Result actual;
        Result reference;

        seed = seed * 1103515245U + 12345U;
        n = (int) (seed % 50U);
        for (int i = 0; i < n; i++) {
            seed = seed * 1103515245U + 12345U;
            values[i] = (int) (seed % 21U) - 10;
        }
        memcpy(expected, values, sizeof(int) * (size_t) n);
        reference = reference_alternate(values, n, expected);
        actual = method->algorithm(values, n);
        if (!reference.valid || !actual.valid || actual.value != values
            || !arrays_equal(values, expected, n)) {
            printf("FAILED: iteration %d\n", iteration);
            print_array(values, n);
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

static const int balanced[] = { 1, 2, 3, -1, -2, -3 };
static const int balanced_out[] = { 1, -1, 2, -2, 3, -3 };
static const int neg_first[] = { -1, 2, -3, 4 };
static const int neg_first_out[] = { 2, -1, 4, -3 };
static const int only_negative[] = { -1, -2, -3 };
static const int only_positive[] = { 1, 2, 3 };
static const int with_zero[] = { 0, -1, 2, -2 };
static const int with_zero_out[] = { 0, -1, 2, -2 };
static const int extra_positive[] = { -1, -2, 3, 4 };
static const int extra_positive_out[] = { 3, -1, 4, -2 };
static const int more_positive[] = { 5, -5, 5, -5, 5 };
static const int more_positive_out[] = { 5, -5, 5, -5, 5 };
static const int more_negative[] = { -4, 1, -5, -6 };
static const int more_negative_out[] = { 1, -4, -5, -6 };
static const int single_positive[] = { 9 };
static const int single_negative[] = { -9 };
static const int empty[] = { 0 };
static const int extremes[] = { INT_MIN, INT_MAX, 0 };
static const int extremes_out[] = { INT_MAX, INT_MIN, 0 };

static const TestCase tests[] = {
    { "A1", balanced, 6, balanced_out, true, "equal counts" },
    { "A2", neg_first, 4, neg_first_out, true, "negative first" },
    { "A3", only_negative, 3, only_negative, true, "only negatives" },
    { "A4", only_positive, 3, only_positive, true, "only non-negatives" },
    { "A5", with_zero, 4, with_zero_out, true, "zero counts as non-negative" },
    { "A6", extra_positive, 4, extra_positive_out, true, "extra positives" },
    { "A7", more_positive, 5, more_positive_out, true, "more positives than negatives" },
    { "A8", more_negative, 4, more_negative_out, true, "extra negatives at the end" },
    { "A9", single_positive, 1, single_positive, true, "single positive" },
    { "A10", single_negative, 1, single_negative, true, "single negative" },
    { "A11", empty, 0, empty, true, "zero length" },
    { "A12", extremes, 3, extremes_out, true, "integer extremes" },
    { "E1", NULL, 3, NULL, false, "null array" },
    { "E2", balanced, -1, NULL, false, "negative length" },
};

/* **********************************************************************
 * Main Test Suite
 * **********************************************************************/

int main(void)
{
    static const MethodCase methods[] = {
        { "Alternate Positive Negative", alternate_positive_negative },
    };
    int test_count = (int) (sizeof(tests) / sizeof(tests[0]));

    printf("############# ALTERNATE POSITIVE NEGATIVE ###############\n\n");
    run_tests(&methods[0], tests, test_count);
    return run_randomised_tests(&methods[0], 5000);
}
