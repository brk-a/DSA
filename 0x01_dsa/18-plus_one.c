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
    int length;
    bool valid;
} Result;

static Result invalid_result(void)
{
    return (Result){ .value = NULL, .length = 0, .valid = false };
}

static Result valid_result(int *values, int length)
{
    return (Result){ .value = values, .length = length, .valid = true };
}

/*
 * Digits must be 0..9. A number with more than one digit may not start
 * with zero, because leading zeros would make the representation
 * ambiguous.
 */
static bool valid_input(const int *array, int n)
{
    if (array == NULL || n <= 0) {
        return false;
    }
    if (n > 1 && array[0] == 0) {
        return false;
    }
    for (int i = 0; i < n; i++) {
        if (array[i] < 0 || array[i] > 9) {
            return false;
        }
    }
    return true;
}

static void reverse_digits(int *values, int n)
{
    for (int i = 0; i < n / 2; i++) {
        int temporary = values[i];

        values[i] = values[n - i - 1];
        values[n - i - 1] = temporary;
    }
}

/* **********************************************************************
 * Algorithms
 * **********************************************************************/

Result plus_one_modular_arithmetic(int *array, int n);

/*
 * Builds the integer in an unsigned long long, adds one, then extracts
 * the digits. When the value does not fit in 64 bits, it falls back to
 * the digit-by-digit method so the answer is still correct.
 *
 * Time complexity: O(n)
 * Space complexity: O(n)
 */
Result plus_one_convert_to_integer(int *array, int n)
{
    unsigned long long value = 0;
    unsigned long long temporary = 0;
    int digits = 0;
    int *result = NULL;
    bool overflow = false;

    if (!valid_input(array, n)) {
        return invalid_result();
    }
    for (int i = 0; i < n; i++) {
        unsigned int digit = (unsigned int) array[i];

        if (value > (ULLONG_MAX - digit) / 10ULL) {
            overflow = true;
            break;
        }
        value = value * 10ULL + digit;
    }
    if (overflow) {
        return plus_one_modular_arithmetic(array, n);
    }
    value += 1ULL;
    temporary = value;
    do {
        digits++;
        temporary /= 10ULL;
    } while (temporary > 0);
    result = malloc((size_t) digits * sizeof(int));
    if (result == NULL) {
        return invalid_result();
    }
    for (int i = digits - 1; i >= 0; i--) {
        result[i] = (int) (value % 10ULL);
        value /= 10ULL;
    }
    return valid_result(result, digits);
}

/*
 * Writes the sum into a buffer of n + 1 slots, leaving slot 0 for a new
 * leading digit. If no carry reaches slot 0, the digits shift left.
 *
 * Time complexity: O(n)
 * Space complexity: O(n)
 */
Result plus_one_modular_arithmetic(int *array, int n)
{
    int *result = NULL;
    int carry = 1;
    int length = n;

    if (!valid_input(array, n)) {
        return invalid_result();
    }
    result = malloc((size_t) (n + 1) * sizeof(int));
    if (result == NULL) {
        return invalid_result();
    }
    result[0] = 0;
    for (int i = n - 1; i >= 0; i--) {
        int sum = array[i] + carry;

        result[i + 1] = sum % 10;
        carry = sum / 10;
    }
    if (carry != 0) {
        result[0] = carry;
        length = n + 1;
    } else {
        memmove(result, result + 1, (size_t) n * sizeof(int));
    }
    return valid_result(result, length);
}

/*
 * Scans the trailing run of nines, turns it into zeros, and increments
 * the digit just before it. If every digit is nine, a new leading one is
 * needed.
 *
 * Time complexity: O(n)
 * Space complexity: O(n)
 */
Result plus_one_check_with_nine(int *array, int n)
{
    int *result = NULL;
    int index = n;
    int length = n;

    if (!valid_input(array, n)) {
        return invalid_result();
    }
    result = malloc((size_t) (n + 1) * sizeof(int));
    if (result == NULL) {
        return invalid_result();
    }
    result[0] = 0;
    for (int i = 0; i < n; i++) {
        result[i + 1] = array[i];
    }
    while (index >= 1 && result[index] == 9) {
        result[index] = 0;
        index--;
    }
    if (index >= 1) {
        result[index]++;
    } else {
        result[0] = 1;
        length = n + 1;
    }
    if (result[0] == 0) {
        memmove(result, result + 1, (size_t) n * sizeof(int));
    }
    return valid_result(result, length);
}

/*
 * Reverses the digits so the least significant digit comes first, adds
 * one with carry, then reverses back. A final carry becomes a new
 * leading one.
 *
 * Time complexity: O(n)
 * Space complexity: O(n)
 */
Result plus_one_reverse_array(int *array, int n)
{
    int *result = NULL;
    int carry = 1;
    int length = n;

    if (!valid_input(array, n)) {
        return invalid_result();
    }
    result = malloc((size_t) (n + 1) * sizeof(int));
    if (result == NULL) {
        return invalid_result();
    }
    for (int i = 0; i < n; i++) {
        result[i] = array[n - i - 1];
    }
    for (int i = 0; i < n; i++) {
        int sum = result[i] + carry;

        result[i] = sum % 10;
        carry = sum / 10;
        if (carry == 0) {
            break;
        }
    }
    if (carry != 0) {
        result[n] = carry;
        length = n + 1;
    }
    reverse_digits(result, length);
    return valid_result(result, length);
}

/* **********************************************************************
 * Test Harness
 * **********************************************************************/

typedef Result (*PlusOneAlgorithm)(int *array, int n);

typedef struct MethodCase {
    const char *name;
    PlusOneAlgorithm algorithm;
} MethodCase;

typedef struct TestCase {
    const char *id;
    const int *input;
    int n;
    const int *expected;
    int expected_length;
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
        actual = method->algorithm(tests[i].input == NULL ? NULL : work,
                                   tests[i].n);
        bool success = actual.valid == tests[i].expected_valid;

        if (success && actual.valid) {
            success = actual.length == tests[i].expected_length
                      && arrays_equal(actual.value, tests[i].expected,
                                      actual.length);
        } else if (success) {
            success = actual.value == NULL && actual.length == 0;
        }
        if (success) {
            passed++;
            printf("PASS %s (%s)\n  result = ", tests[i].id,
                   tests[i].description);
            print_array(actual.value, actual.length);
            printf("\n");
        } else {
            printf("FAIL %s (%s)\n  expected = ", tests[i].id,
                   tests[i].description);
            print_array(tests[i].expected, tests[i].expected_length);
            printf(", valid = %s\n  actual   = ",
                   tests[i].expected_valid ? "true" : "false");
            print_array(actual.value, actual.length);
            printf(", valid = %s\n", actual.valid ? "true" : "false");
        }
        free(actual.value);
        free(work);
    }
    print_results(passed, test_count - passed, test_count);
}

static int reference_plus_one(const int *source, int n, int *target)
{
    int carry = 1;
    int length = n;

    for (int i = n - 1; i >= 0; i--) {
        int sum = source[i] + carry;

        target[i] = sum % 10;
        carry = sum / 10;
    }
    if (carry != 0) {
        memmove(target + 1, target, (size_t) n * sizeof(int));
        target[0] = 1;
        length = n + 1;
    }
    return length;
}

static int run_randomised_tests(const MethodCase *methods, int method_count,
                                int iterations)
{
    unsigned int seed = 20261228U;
    int values[40];
    int original[40];
    int expected[41];

    print_separator();
    printf("Randomised Cross Checks\n");
    print_separator();
    for (int iteration = 1; iteration <= iterations; iteration++) {
        int n = 0;
        int expected_length = 0;

        seed = seed * 1103515245U + 12345U;
        n = (int) (seed % 30U) + 1;
        seed = seed * 1103515245U + 12345U;
        values[0] = (int) (seed % 9U) + 1;
        for (int i = 1; i < n; i++) {
            seed = seed * 1103515245U + 12345U;
            values[i] = (int) (seed % 10U);
        }
        memcpy(original, values, sizeof(int) * (size_t) n);
        expected_length = reference_plus_one(values, n, expected);
        for (int m = 0; m < method_count; m++) {
            Result actual = methods[m].algorithm(values, n);
            bool ok = actual.valid == true
                      && actual.length == expected_length
                      && arrays_equal(actual.value, expected, expected_length)
                      && memcmp(values, original,
                                sizeof(int) * (size_t) n) == 0;

            free(actual.value);
            if (!ok) {
                printf("FAILED: %s, iteration %d\n", methods[m].name,
                       iteration);
                print_array(original, n);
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

static const int simple[] = { 1, 2, 3 };
static const int simple_out[] = { 1, 2, 4 };
static const int descending[] = { 4, 3, 2, 1 };
static const int descending_out[] = { 4, 3, 2, 2 };
static const int single_nine[] = { 9 };
static const int single_nine_out[] = { 1, 0 };
static const int all_nines[] = { 9, 9, 9 };
static const int all_nines_out[] = { 1, 0, 0, 0 };
static const int mixed_nines[] = { 1, 9, 9 };
static const int mixed_nines_out[] = { 2, 0, 0 };
static const int zero[] = { 0 };
static const int zero_out[] = { 1 };
static const int eight_nines[] = { 8, 9, 9 };
static const int eight_nines_out[] = { 9, 0, 0 };
static const int trailing_zero[] = { 1, 0, 0, 0 };
static const int trailing_zero_out[] = { 1, 0, 0, 1 };
static const int many_nines[] = {
    2, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9
};
static const int many_nines_out[] = {
    3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
static const int huge_nines[] = {
    9, 9, 9, 9, 9, 9, 9, 9, 9, 9,
    9, 9, 9, 9, 9, 9, 9, 9, 9, 9
};
static const int huge_nines_out[] = {
    1, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
static const int bad_digit[] = { 1, 10 };
static const int negative_digit[] = { -1, 2 };
static const int leading_zero[] = { 0, 1 };
static const int empty[] = { 0 };

static const TestCase tests[] = {
    { "A1", simple, 3, simple_out, 3, true, "add one, no carry" },
    { "A2", descending, 4, descending_out, 4, true, "longer no-carry case" },
    { "A3", single_nine, 1, single_nine_out, 2, true, "single nine" },
    { "A4", all_nines, 3, all_nines_out, 4, true, "all nines" },
    { "A5", mixed_nines, 3, mixed_nines_out, 3, true, "trailing nines" },
    { "A6", zero, 1, zero_out, 1, true, "zero becomes one" },
    { "A7", eight_nines, 3, eight_nines_out, 3, true, "leading eight with nines" },
    { "A8", trailing_zero, 4, trailing_zero_out, 4, true, "trailing zeros" },
    { "A9", many_nines, 12, many_nines_out, 12, true, "long run of nines" },
    { "A10", huge_nines, 20, huge_nines_out, 21, true, "exceeds 64-bit integer" },
    { "E1", NULL, 3, NULL, 0, false, "null with positive n" },
    { "E2", empty, 0, NULL, 0, false, "zero length" },
    { "E3", simple, -1, NULL, 0, false, "negative length" },
    { "E4", bad_digit, 2, NULL, 0, false, "digit above nine" },
    { "E5", negative_digit, 2, NULL, 0, false, "negative digit" },
    { "E6", leading_zero, 2, NULL, 0, false, "leading zero" },
};

/* **********************************************************************
 * Main Test Suite
 * **********************************************************************/

int main(void)
{
    static const MethodCase methods[] = {
        { "Convert to Integer", plus_one_convert_to_integer },
        { "Modular Arithmetic", plus_one_modular_arithmetic },
        { "Check with Nine", plus_one_check_with_nine },
        { "Reverse Array", plus_one_reverse_array },
    };
    int method_count = (int) (sizeof(methods) / sizeof(methods[0]));
    int test_count = (int) (sizeof(tests) / sizeof(tests[0]));

    printf("######################## PLUS ONE ########################\n\n");
    for (int i = 0; i < method_count; i++) {
        run_tests(&methods[i], tests, test_count);
    }
    return run_randomised_tests(methods, method_count, 5000);
}
