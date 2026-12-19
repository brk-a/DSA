#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

/* **********************************************************************
 * Result
 * **********************************************************************/

typedef struct Result {
    int value;
    bool valid;
} Result;

static Result invalid_result(void)
{
    return (Result){ .value = 0, .valid = false };
}

static Result valid_result(int value)
{
    return (Result){ .value = value, .valid = true };
}

/* **********************************************************************
 * Stack
 * **********************************************************************/

struct Stack {
    int *array;
    int top;
    int capacity;
};

struct Stack *create_stack(int capacity)
{
    struct Stack *stack = malloc(sizeof(struct Stack));

    if (stack == NULL) {
        return NULL;
    }
    stack->array = malloc((size_t) capacity * sizeof(int));
    if (stack->array == NULL) {
        free(stack);
        return NULL;
    }
    stack->capacity = capacity;
    stack->top = -1;
    return stack;
}

void destroy_stack(struct Stack *stack)
{
    if (stack != NULL) {
        free(stack->array);
        free(stack);
    }
}

bool is_full(const struct Stack *stack)
{
    return stack->top == stack->capacity - 1;
}

bool is_empty(const struct Stack *stack)
{
    return stack->top == -1;
}

void push(struct Stack *stack, int item)
{
    if (is_full(stack)) {
        return;
    }
    stack->top++;
    stack->array[stack->top] = item;
}

/* Callers must check is_empty() first. */
int pop(struct Stack *stack)
{
    int item = stack->array[stack->top];

    stack->top--;
    return item;
}

/* Callers must check is_empty() first. */
int peek(const struct Stack *stack)
{
    return stack->array[stack->top];
}

/* **********************************************************************
 * Helpers
 * **********************************************************************/

static int max_int(int first, int second)
{
    return first > second ? first : second;
}

static int min_int(int first, int second)
{
    return first < second ? first : second;
}

static bool valid_input(const int *array, int n)
{
    if (array == NULL || n <= 0) {
        return false;
    }
    for (int i = 0; i < n; i++) {
        if (array[i] < 0) {
            return false;
        }
    }
    return true;
}

/* **********************************************************************
 * Algorithms
 * **********************************************************************/

/*
 * For each bar, scans left and right for the tallest bar.
 *
 * Time complexity: O(n^2)
 * Space complexity: O(1)
 */
Result trap_rainwater_brute_force(const int *array, int n)
{
    int result = 0;

    if (!valid_input(array, n)) {
        return invalid_result();
    }
    for (int i = 1; i < n - 1; i++) {
        int left = array[i];
        int right = array[i];

        for (int j = 0; j < i; j++) {
            left = max_int(left, array[j]);
        }
        for (int j = i + 1; j < n; j++) {
            right = max_int(right, array[j]);
        }
        result += min_int(left, right) - array[i];
    }
    return valid_result(result);
}

/*
 * Precomputes the tallest bar to the left and right of each index.
 *
 * Time complexity: O(n)
 * Space complexity: O(n)
 */
Result trap_rainwater_prefix_suffix(const int *array, int n)
{
    int *left = NULL;
    int *right = NULL;
    int result = 0;

    if (!valid_input(array, n)) {
        return invalid_result();
    }
    left = malloc((size_t) n * sizeof(int));
    right = malloc((size_t) n * sizeof(int));
    if (left == NULL || right == NULL) {
        free(left);
        free(right);
        return invalid_result();
    }
    left[0] = array[0];
    for (int i = 1; i < n; i++) {
        left[i] = max_int(left[i - 1], array[i]);
    }
    right[n - 1] = array[n - 1];
    for (int i = n - 2; i >= 0; i--) {
        right[i] = max_int(right[i + 1], array[i]);
    }
    for (int i = 0; i < n; i++) {
        result += min_int(left[i], right[i]) - array[i];
    }
    free(left);
    free(right);
    return valid_result(result);
}

/*
 * Moves inward from both ends, always processing the side
 * with the smaller running maximum.
 *
 * Time complexity: O(n)
 * Space complexity: O(1)
 */
Result trap_rainwater_two_pointers(const int *array, int n)
{
    int left = 0;
    int right = n - 1;
    int left_max = 0;
    int right_max = 0;
    int result = 0;

    if (!valid_input(array, n)) {
        return invalid_result();
    }
    while (left <= right) {
        if (left_max <= right_max) {
            left_max = max_int(left_max, array[left]);
            result += left_max - array[left];
            left++;
        } else {
            right_max = max_int(right_max, array[right]);
            result += right_max - array[right];
            right--;
        }
    }
    return valid_result(result);
}

/*
 * Keeps a stack of indexes with non-increasing heights. When a taller
 * bar arrives, the popped bar is the bottom of a water-filled basin.
 *
 * Time complexity: O(n)
 * Space complexity: O(n)
 */
Result trap_rainwater_stack(const int *array, int n)
{
    struct Stack *stack = NULL;
    int result = 0;

    if (!valid_input(array, n)) {
        return invalid_result();
    }
    stack = create_stack(n);
    if (stack == NULL) {
        return invalid_result();
    }
    for (int i = 0; i < n; i++) {
        while (!is_empty(stack) && array[peek(stack)] < array[i]) {
            int bottom = array[pop(stack)];
            int distance = 0;
            int height = 0;

            if (is_empty(stack)) {
                break;
            }
            distance = i - peek(stack) - 1;
            height = min_int(array[peek(stack)], array[i]) - bottom;
            result += distance * height;
        }
        push(stack, i);
    }
    destroy_stack(stack);
    return valid_result(result);
}

/* **********************************************************************
 * Test Harness
 * **********************************************************************/

typedef struct TestCase {
    const char *id;
    const int *array;
    int n;
    int expected;
    bool expected_valid;
    const char *description;
} TestCase;

typedef Result (*TrapAlgorithm)(const int *array, int n);

typedef struct MethodCase {
    const char *name;
    TrapAlgorithm algorithm;
} MethodCase;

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
                       && actual.value == tests[i].expected;

        if (success) {
            passed++;
            printf("PASS %s (%s)\n", tests[i].id, tests[i].description);
            printf("  water = %d, valid = %s\n", actual.value,
                   actual.valid ? "true" : "false");
        } else {
            printf("FAIL %s (%s)\n", tests[i].id, tests[i].description);
            printf("  expected = %d, valid = %s\n", tests[i].expected,
                   tests[i].expected_valid ? "true" : "false");
            printf("  actual   = %d, valid = %s\n", actual.value,
                   actual.valid ? "true" : "false");
        }
    }
    print_results(passed, test_count - passed, test_count);
}

static int run_randomised_tests(const MethodCase *methods, int method_count,
                                int iterations)
{
    unsigned int seed = 20261212U;
    int values[64];

    print_separator();
    printf("Randomised Cross Checks\n");
    print_separator();
    for (int iteration = 1; iteration <= iterations; iteration++) {
        int n = 0;
        Result expected;

        seed = seed * 1103515245U + 12345U;
        n = (int) (seed % 60U) + 1;
        for (int i = 0; i < n; i++) {
            seed = seed * 1103515245U + 12345U;
            values[i] = (int) (seed % 21U);
        }
        expected = trap_rainwater_brute_force(values, n);
        for (int m = 0; m < method_count; m++) {
            Result actual = methods[m].algorithm(values, n);

            if (actual.valid != expected.valid
                || actual.value != expected.value) {
                printf("FAILED: %s, iteration %d, expected %d, got %d\n",
                       methods[m].name, iteration, expected.value,
                       actual.value);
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

static const int classic[] = { 0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1 };
static const int second[] = { 4, 2, 0, 3, 2, 5 };
static const int ascending[] = { 1, 2, 3, 4, 5 };
static const int descending[] = { 5, 4, 3, 2, 1 };
static const int flat[] = { 3, 3, 3, 3 };
static const int valley[] = { 3, 0, 3 };
static const int wide_valley[] = { 5, 0, 0, 0, 5 };
static const int two_basins[] = { 3, 0, 2, 0, 4 };
static const int zeros[] = { 0, 0, 0 };
static const int two_bars[] = { 4, 2 };
static const int single[] = { 7 };
static const int negative_height[] = { 2, -1, 2 };

static const TestCase tests[] = {
    { "A1", classic, 12, 6, true, "classic example" },
    { "A2", second, 6, 9, true, "second classic example" },
    { "A3", ascending, 5, 0, true, "ascending bars" },
    { "A4", descending, 5, 0, true, "descending bars" },
    { "A5", flat, 4, 0, true, "flat bars" },
    { "A6", valley, 3, 3, true, "single valley" },
    { "A7", wide_valley, 5, 15, true, "wide valley" },
    { "A8", two_basins, 5, 7, true, "two basins" },
    { "A9", zeros, 3, 0, true, "all zeros" },
    { "A10", two_bars, 2, 0, true, "two bars" },
    { "A11", single, 1, 0, true, "single bar" },
    { "E1", NULL, 0, 0, false, "null array" },
    { "E2", zeros, 0, 0, false, "zero length" },
    { "E3", zeros, -1, 0, false, "negative length" },
    { "E4", negative_height, 3, 0, false, "negative height" },
};

/* **********************************************************************
 * Main Test Suite
 * **********************************************************************/

int main(void)
{
    static const MethodCase methods[] = {
        { "Brute Force", trap_rainwater_brute_force },
        { "Prefix and Suffix", trap_rainwater_prefix_suffix },
        { "Two Pointers", trap_rainwater_two_pointers },
        { "Stack", trap_rainwater_stack },
    };
    int method_count = (int) (sizeof(methods) / sizeof(methods[0]));
    int test_count = (int) (sizeof(tests) / sizeof(tests[0]));

    printf("################## TRAPPING RAIN WATER ###################\n\n");
    for (int i = 0; i < method_count; i++) {
        run_tests(&methods[i], tests, test_count);
    }
    return run_randomised_tests(methods, method_count, 5000);
}
