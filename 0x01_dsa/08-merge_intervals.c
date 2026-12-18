#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* **********************************************************************
 * Types
 * **********************************************************************/

typedef struct Interval {
    int start;
    int end;
} Interval;

typedef struct Result {
    Interval *intervals;
    int count;
    bool valid;
} Result;

static Result invalid_result(void)
{
    return (Result){ .intervals = NULL, .count = 0, .valid = false };
}

static Result empty_result(void)
{
    return (Result){ .intervals = NULL, .count = 0, .valid = true };
}

static int max_int(int first, int second)
{
    return first > second ? first : second;
}

static int min_int(int first, int second)
{
    return first < second ? first : second;
}

/*
 * C arrays do not carry their length, so the caller must pass n.
 *
 * Input is valid when n >= 0, intervals is not NULL when n > 0, and
 * every interval has start <= end. n == 0 is valid and yields an
 * empty result.
 */
static bool valid_input(const Interval *intervals, int n)
{
    if (n < 0 || (n > 0 && intervals == NULL)) {
        return false;
    }
    for (int i = 0; i < n; i++) {
        if (intervals[i].start > intervals[i].end) {
            return false;
        }
    }
    return true;
}

static bool overlaps(Interval first, Interval second)
{
    return first.start <= second.end && second.start <= first.end;
}

static int compare_by_start(const void *first, const void *second)
{
    const Interval *left = first;
    const Interval *right = second;

    return (left->start > right->start) - (left->start < right->start);
}

/* **********************************************************************
 * Algorithms
 * **********************************************************************/

/*
 * Absorbs every unused interval that overlaps current. Returns true if
 * current grew, because a wider interval may now overlap more intervals.
 */
static bool absorb_overlaps(const Interval *intervals, bool *used, int n,
                            Interval *current)
{
    bool changed = false;

    for (int j = 0; j < n; j++) {
        if (!used[j] && overlaps(*current, intervals[j])) {
            current->start = min_int(current->start, intervals[j].start);
            current->end = max_int(current->end, intervals[j].end);
            used[j] = true;
            changed = true;
        }
    }
    return changed;
}

/*
 * Takes each unused interval and keeps comparing it against every other
 * unused interval until nothing more overlaps it. The input need not be
 * sorted, and is not modified.
 *
 * Time complexity: O(n^2) to O(n^3) in the worst case
 * Space complexity: O(n)
 */
Result merge_intervals_compare_all_overlaps(const Interval *intervals, int n)
{
    Interval *output = NULL;
    bool *used = NULL;
    int count = 0;

    if (!valid_input(intervals, n)) {
        return invalid_result();
    }
    if (n == 0) {
        return empty_result();
    }
    output = malloc((size_t) n * sizeof(Interval));
    used = calloc((size_t) n, sizeof(bool));
    if (output == NULL || used == NULL) {
        free(output);
        free(used);
        return invalid_result();
    }
    for (int i = 0; i < n; i++) {
        Interval current = intervals[i];

        if (used[i]) {
            continue;
        }
        used[i] = true;
        while (absorb_overlaps(intervals, used, n, &current)) {
        }
        output[count] = current;
        count++;
    }
    free(used);
    qsort(output, (size_t) count, sizeof(Interval), compare_by_start);
    return (Result){ .intervals = output, .count = count, .valid = true };
}

/*
 * Sorts a copy by start, then sweeps once. Each interval either extends
 * the last merged interval or starts a new one.
 *
 * Time complexity: O(n log n)
 * Space complexity: O(n)
 */
Result merge_intervals_check_last_merged(const Interval *intervals, int n)
{
    Interval *output = NULL;
    int count = 0;

    if (!valid_input(intervals, n)) {
        return invalid_result();
    }
    if (n == 0) {
        return empty_result();
    }
    output = malloc((size_t) n * sizeof(Interval));
    if (output == NULL) {
        return invalid_result();
    }
    memcpy(output, intervals, (size_t) n * sizeof(Interval));
    qsort(output, (size_t) n, sizeof(Interval), compare_by_start);
    for (int i = 0; i < n; i++) {
        if (count > 0 && output[i].start <= output[count - 1].end) {
            output[count - 1].end = max_int(output[count - 1].end,
                                            output[i].end);
        } else {
            output[count] = output[i];
            count++;
        }
    }
    return (Result){ .intervals = output, .count = count, .valid = true };
}

/* **********************************************************************
 * Test Harness
 * **********************************************************************/

typedef Result (*MergeAlgorithm)(const Interval *intervals, int n);

typedef struct MethodCase {
    const char *name;
    MergeAlgorithm algorithm;
} MethodCase;

typedef struct TestCase {
    const char *id;
    const Interval *intervals;
    int n;
    const Interval *expected;
    int expected_count;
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

static void print_intervals(const Interval *values, int count)
{
    printf("[");
    for (int i = 0; i < count; i++) {
        printf("[%d, %d]%s", values[i].start, values[i].end,
               i + 1 < count ? ", " : "");
    }
    printf("]");
}

static bool intervals_equal(const Interval *first, const Interval *second,
                            int count)
{
    for (int i = 0; i < count; i++) {
        if (first[i].start != second[i].start
            || first[i].end != second[i].end) {
            return false;
        }
    }
    return true;
}

static bool result_matches(Result actual, const TestCase *test)
{
    if (actual.valid != test->expected_valid) {
        return false;
    }
    if (!actual.valid) {
        return actual.intervals == NULL && actual.count == 0;
    }
    return actual.count == test->expected_count
           && intervals_equal(actual.intervals, test->expected, actual.count);
}

static void run_tests(const MethodCase *method, const TestCase *tests,
                      int test_count)
{
    int passed = 0;

    print_separator();
    printf("%s\n", method->name);
    print_separator();
    for (int i = 0; i < test_count; i++) {
        Result actual = method->algorithm(tests[i].intervals, tests[i].n);

        if (result_matches(actual, &tests[i])) {
            passed++;
            printf("PASS %s (%s)\n  result = ", tests[i].id,
                   tests[i].description);
            print_intervals(actual.intervals, actual.count);
            printf("\n");
        } else {
            printf("FAIL %s (%s)\n  expected = ", tests[i].id,
                   tests[i].description);
            print_intervals(tests[i].expected, tests[i].expected_count);
            printf(", valid = %s\n  actual   = ",
                   tests[i].expected_valid ? "true" : "false");
            print_intervals(actual.intervals, actual.count);
            printf(", valid = %s\n", actual.valid ? "true" : "false");
        }
        free(actual.intervals);
    }
    print_results(passed, test_count - passed, test_count);
}

/*
 * Reference oracle. Each integer x covers cell 2x and the gap after it
 * covers cell 2x + 1, so [1, 2] and [2, 3] touch while [1, 2] and [3, 4]
 * do not. Maximal covered runs are the merged intervals.
 */
static int reference_merge(const Interval *intervals, int n, Interval *out)
{
    bool covered[1024];
    int count = 0;

    memset(covered, 0, sizeof(covered));
    for (int i = 0; i < n; i++) {
        for (int c = 2 * intervals[i].start; c <= 2 * intervals[i].end; c++) {
            covered[c] = true;
        }
    }
    for (int c = 0; c < 1023; c++) {
        if (covered[c] && (c == 0 || !covered[c - 1])) {
            int end = c;

            while (covered[end + 1]) {
                end++;
            }
            out[count].start = c / 2;
            out[count].end = end / 2;
            count++;
        }
    }
    return count;
}

static int run_randomised_tests(const MethodCase *methods, int method_count,
                                int iterations)
{
    unsigned int seed = 20261214U;
    Interval intervals[16];
    Interval backup[16];
    Interval expected[16];

    print_separator();
    printf("Randomised Cross Checks\n");
    print_separator();
    for (int iteration = 1; iteration <= iterations; iteration++) {
        int n = 0;
        int expected_count = 0;

        seed = seed * 1103515245U + 12345U;
        n = (int) (seed % 13U);
        for (int i = 0; i < n; i++) {
            seed = seed * 1103515245U + 12345U;
            intervals[i].start = (int) (seed % 60U);
            seed = seed * 1103515245U + 12345U;
            intervals[i].end = intervals[i].start + (int) (seed % 11U);
        }
        memcpy(backup, intervals, sizeof(Interval) * (size_t) n);
        expected_count = reference_merge(intervals, n, expected);
        for (int m = 0; m < method_count; m++) {
            Result actual = methods[m].algorithm(intervals, n);
            bool ok = actual.valid && actual.count == expected_count
                      && intervals_equal(actual.intervals, expected,
                                         expected_count)
                      && intervals_equal(intervals, backup, n);

            free(actual.intervals);
            if (!ok) {
                printf("FAILED: %s, iteration %d\n", methods[m].name,
                       iteration);
                print_intervals(backup, n);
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

static const Interval classic_in[] = { {1, 3}, {2, 6}, {8, 10}, {15, 18} };
static const Interval classic_out[] = { {1, 6}, {8, 10}, {15, 18} };
static const Interval touch_in[] = { {1, 4}, {4, 5} };
static const Interval touch_out[] = { {1, 5} };
static const Interval unsorted_in[] = { {8, 10}, {1, 3}, {2, 6} };
static const Interval unsorted_out[] = { {1, 6}, {8, 10} };
static const Interval chain_in[] = { {1, 2}, {5, 6}, {2, 5} };
static const Interval chain_out[] = { {1, 6} };
static const Interval contained_in[] = { {1, 10}, {2, 3}, {4, 5} };
static const Interval contained_out[] = { {1, 10} };
static const Interval single_in[] = { {4, 7} };
static const Interval duplicate_in[] = { {1, 2}, {1, 2} };
static const Interval duplicate_out[] = { {1, 2} };
static const Interval disjoint_in[] = { {5, 6}, {1, 2}, {3, 4} };
static const Interval disjoint_out[] = { {1, 2}, {3, 4}, {5, 6} };
static const Interval negative_in[] = { {-5, -1}, {-3, 2}, {10, 12} };
static const Interval negative_out[] = { {-5, 2}, {10, 12} };
static const Interval point_in[] = { {3, 3}, {3, 3}, {5, 5} };
static const Interval point_out[] = { {3, 3}, {5, 5} };
static const Interval reversed_in[] = { {5, 1} };

static const TestCase tests[] = {
    { "A1", classic_in, 4, classic_out, 3, true, "classic example" },
    { "A2", touch_in, 2, touch_out, 1, true, "touching endpoints merge" },
    { "A3", unsorted_in, 3, unsorted_out, 2, true, "unsorted input" },
    { "A4", chain_in, 3, chain_out, 1, true, "chain needs several passes" },
    { "A5", contained_in, 3, contained_out, 1, true, "contained intervals" },
    { "A6", single_in, 1, single_in, 1, true, "single interval" },
    { "A7", duplicate_in, 2, duplicate_out, 1, true, "duplicates" },
    { "A8", disjoint_in, 3, disjoint_out, 3, true, "disjoint, unsorted" },
    { "A9", negative_in, 3, negative_out, 2, true, "negative values" },
    { "A10", point_in, 3, point_out, 2, true, "point intervals" },
    { "A11", NULL, 0, NULL, 0, true, "empty input" },
    { "E1", NULL, 3, NULL, 0, false, "null with positive n" },
    { "E2", classic_in, -1, NULL, 0, false, "negative n" },
    { "E3", reversed_in, 1, NULL, 0, false, "start greater than end" },
};

/* **********************************************************************
 * Main Test Suite
 * **********************************************************************/

int main(void)
{
    static const MethodCase methods[] = {
        { "Compare All Overlaps", merge_intervals_compare_all_overlaps },
        { "Check Last Merged", merge_intervals_check_last_merged },
    };
    int method_count = (int) (sizeof(methods) / sizeof(methods[0]));
    int test_count = (int) (sizeof(tests) / sizeof(tests[0]));

    printf("##################### MERGE INTERVALS ####################\n\n");
    for (int i = 0; i < method_count; i++) {
        run_tests(&methods[i], tests, test_count);
    }
    return run_randomised_tests(methods, method_count, 5000);
}
