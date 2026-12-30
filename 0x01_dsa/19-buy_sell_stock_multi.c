#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MIN_INT INT_MIN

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
 * A non-NULL array with n >= 0 is valid. No prices means no trades and
 * therefore zero profit.
 */
static bool valid_input(const int *array, int n)
{
    return array != NULL && n >= 0;
}

/* **********************************************************************
 * Algorithms
 * **********************************************************************/

static long long brute_force_recursive(const int *prices, int n, int day,
                                       bool holding, long long buy_price)
{
    long long best = 0;

    if (day == n) {
        return 0;
    }
    if (holding) {
        long long hold = brute_force_recursive(
            prices, n, day + 1, true, buy_price);
        long long sell = prices[day] - buy_price
                         + brute_force_recursive(
                               prices, n, day + 1, false, 0);

        best = hold > sell ? hold : sell;
    } else {
        long long skip = brute_force_recursive(
            prices, n, day + 1, false, 0);
        long long buy = brute_force_recursive(
            prices, n, day + 1, true, prices[day]);

        best = skip > buy ? skip : buy;
    }
    return best;
}

/*
 * Explores every valid sequence of buy and sell decisions. Only one
 * share is held at a time, which is sufficient for unlimited
 * transactions.
 *
 * Time complexity: O(2^n)
 * Space complexity: O(n) recursion depth
 */
Result buy_sell_stock_multi_brute_force(const int *array, int n)
{
    if (!valid_input(array, n)) {
        return invalid_result();
    }
    return valid_result(brute_force_recursive(array, n, 0, false, 0));
}

/*
 * Splits the prices into increasing runs. Buy at each local minimum and
 * sell at the following local maximum, adding every run's gain.
 *
 * Time complexity: O(n)
 * Space complexity: O(1)
 */
Result buy_sell_stock_multi_local_max_min(const int *array, int n)
{
    long long local_min = 0;
    long long local_max = 0;
    long long max_profit = 0;
    int i = 0;

    if (!valid_input(array, n)) {
        return invalid_result();
    }
    if (n < 2) {
        return valid_result(0);
    }
    while (i < n - 1) {
        while (i < n - 1 && array[i] >= array[i + 1]) {
            i++;
        }
        local_min = array[i];
        while (i < n - 1 && array[i] <= array[i + 1]) {
            i++;
        }
        local_max = array[i];
        max_profit += local_max - local_min;
    }
    return valid_result(max_profit);
}

/*
 * Every upward step can be captured as a separate one-day transaction.
 * Summing all positive daily differences equals the best possible total
 * because consecutive gains telescope into run profits.
 *
 * Time complexity: O(n)
 * Space complexity: O(1)
 */
Result buy_sell_stock_multi_accumulating_profit(const int *array, int n)
{
    long long max_profit = 0;

    if (!valid_input(array, n)) {
        return invalid_result();
    }
    for (int i = 1; i < n; i++) {
        if (array[i] > array[i - 1]) {
            max_profit += (long long) array[i] - array[i - 1];
        }
    }
    return valid_result(max_profit);
}

/* **********************************************************************
 * Test Harness
 * **********************************************************************/

typedef Result (*StockAlgorithm)(const int *array, int n);

typedef struct MethodCase {
    const char *name;
    StockAlgorithm algorithm;
} MethodCase;

typedef struct TestCase {
    const char *id;
    const int *input;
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
        Result actual = method->algorithm(tests[i].input, tests[i].n);
        bool success = actual.valid == tests[i].expected_valid
                       && (!actual.valid || actual.value == tests[i].expected);

        if (success) {
            passed++;
            printf("PASS %s (%s)\n  max profit = %lld\n", tests[i].id,
                   tests[i].description, actual.value);
        } else {
            printf("FAIL %s (%s)\n  expected = %lld, valid = %s\n",
                   tests[i].id, tests[i].description, tests[i].expected,
                   tests[i].expected_valid ? "true" : "false");
            printf("  actual   = %lld, valid = %s\n", actual.value,
                   actual.valid ? "true" : "false");
        }
    }
    print_results(passed, test_count - passed, test_count);
}

static long long reference_profit(const int *prices, int n)
{
    long long profit = 0;

    for (int i = 1; i < n; i++) {
        if (prices[i] > prices[i - 1]) {
            profit += (long long) prices[i] - prices[i - 1];
        }
    }
    return profit;
}

static int run_randomised_tests(const MethodCase *methods, int method_count,
                                int iterations)
{
    unsigned int seed = 20261229U;
    int prices[40];

    print_separator();
    printf("Randomised Cross Checks\n");
    print_separator();
    for (int iteration = 1; iteration <= iterations; iteration++) {
        int n = 0;
        long long expected = 0;

        seed = seed * 1103515245U + 12345U;
        n = (int) (seed % 40U);
        for (int i = 0; i < n; i++) {
            seed = seed * 1103515245U + 12345U;
            prices[i] = (int) (seed % 101U);
        }
        expected = reference_profit(prices, n);
        for (int m = 0; m < method_count; m++) {
            Result actual = methods[m].algorithm(prices, n);

            if (!actual.valid || actual.value != expected) {
                printf("FAILED: %s, iteration %d\n", methods[m].name,
                       iteration);
                print_array(prices, n);
                printf("\n");
                return 1;
            }
        }
    }
    printf("All %d randomised tests passed.\n\n", iterations);
    return 0;
}

static int run_brute_force_cross_checks(const MethodCase *method,
                                        int iterations)
{
    unsigned int seed = 777001U;
    int prices[14];

    print_separator();
    printf("Brute Force Cross Checks\n");
    print_separator();
    for (int iteration = 1; iteration <= iterations; iteration++) {
        int n = 0;
        long long expected = 0;
        Result actual;

        seed = seed * 1103515245U + 12345U;
        n = (int) (seed % 13U);
        for (int i = 0; i < n; i++) {
            seed = seed * 1103515245U + 12345U;
            prices[i] = (int) (seed % 25U);
        }
        expected = reference_profit(prices, n);
        actual = method->algorithm(prices, n);
        if (!actual.valid || actual.value != expected) {
            printf("FAILED: brute force, iteration %d\n", iteration);
            print_array(prices, n);
            printf("\n");
            return 1;
        }
    }
    printf("All %d brute force checks passed.\n\n", iterations);
    return 0;
}

/* **********************************************************************
 * Test Data
 * **********************************************************************/

static const int classic[] = { 7, 1, 5, 3, 6, 4 };
static const int increasing[] = { 1, 2, 3, 4, 5 };
static const int decreasing[] = { 7, 6, 4, 3, 1 };
static const int flat[] = { 3, 3, 3, 3 };
static const int zigzag[] = { 1, 4, 2, 7 };
static const int late_jump[] = { 5, 4, 3, 2, 1, 10 };
static const int repeat_rises[] = { 1, 2, 1, 2, 1, 2 };
static const int two_prices[] = { 2, 8 };
static const int one_price[] = { 6 };
static const int empty[] = { 0 };
static const int extremes[] = { INT_MIN, INT_MAX, 0, INT_MAX };

static const TestCase tests[] = {
    { "A1", classic, 6, 7, true, "classic multiple transactions" },
    { "A2", increasing, 5, 4, true, "strictly increasing" },
    { "A3", decreasing, 5, 0, true, "strictly decreasing" },
    { "A4", flat, 4, 0, true, "constant prices" },
    { "A5", zigzag, 4, 8, true, "two profitable runs" },
    { "A6", late_jump, 6, 9, true, "one late large jump" },
    { "A7", repeat_rises, 6, 3, true, "repeated small rises" },
    { "A8", two_prices, 2, 6, true, "two prices" },
    { "A9", one_price, 1, 0, true, "single price" },
    { "A10", empty, 0, 0, true, "zero prices" },
    { "A11", extremes, 4, 6442450942LL, true, "integer extremes" },
    { "E1", NULL, 3, 0, false, "null array" },
    { "E2", classic, -1, 0, false, "negative length" },
};

/* **********************************************************************
 * Main Test Suite
 * **********************************************************************/

int main(void)
{
    static const MethodCase methods[] = {
        { "Brute Force", buy_sell_stock_multi_brute_force },
        { "Local Max Min", buy_sell_stock_multi_local_max_min },
        { "Accumulating Profit", buy_sell_stock_multi_accumulating_profit },
    };
    int method_count = (int) (sizeof(methods) / sizeof(methods[0]));
    int test_count = (int) (sizeof(tests) / sizeof(tests[0]));

    printf("############### BUY AND SELL STOCK MULTI ################\n\n");
    for (int i = 0; i < method_count; i++) {
        run_tests(&methods[i], tests, test_count);
    }
    if (run_randomised_tests(&methods[1], 2, 5000) != 0) {
        return 1;
    }
    return run_brute_force_cross_checks(&methods[0], 300);
}
