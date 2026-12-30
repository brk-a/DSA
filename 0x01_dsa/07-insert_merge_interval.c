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

static int max_int(int first, int second)
{
    return first > second ? first : second;
}

static int min_int(int first, int second)
{
    return first < second ? first : second;
}

/*
 * Input is valid when:
 *   - new_interval is not NULL and start <= end
 *   - n >= 0, and intervals is not NULL when n > 0
 *   - every interval has start <= end
 *   - intervals are sorted and do not overlap or touch
 */
static bool valid_input(const Interval *intervals, int n,
                        const Interval *new_interval)
{
    if (new_interval == NULL || n < 0 || (n > 0 && intervals == NULL)) {
        return false;
    }
    if (new_interval->start > new_interval->end) {
        return false;
    }
    for (int i = 0; i < n; i++) {
        if (intervals[i].start > intervals[i].end) {
            return false;
        }
        if (i > 0 && intervals[i - 1].end >= intervals[i].start) {
            return false;
        }
    }
    return true;
}

/* **********************************************************************
 * Algorithms
 * **********************************************************************/

/*
 * Inserts new_interval at its sorted position, then runs the standard
 * merge-intervals pass over the combined list.
 *
 * Time complexity: O(n)
 * Space complexity: O(n)
 */
Result insert_merge_interval_insert_merge(const Interval *intervals, int n,
                                          const Interval *new_interval)
{
    Interval *all = NULL;
    Interval *merged = NULL;
    int position = 0;
    int count = 0;

    if (!valid_input(intervals, n, new_interval)) {
        return invalid_result();
    }
    all = malloc((size_t) (n + 1) * sizeof(Interval));
    merged = malloc((size_t) (n + 1) * sizeof(Interval));
    if (all == NULL || merged == NULL) {
        free(all);
        free(merged);
        return invalid_result();
    }
    while (position < n && intervals[position].start < new_interval->start) {
        all[position] = intervals[position];
        position++;
    }
    all[position] = *new_interval;
    for (int i = position; i < n; i++) {
        all[i + 1] = intervals[i];
    }
    for (int i = 0; i < n + 1; i++) {
        if (count > 0 && all[i].start <= merged[count - 1].end) {
            merged[count - 1].end = max_int(merged[count - 1].end, all[i].end);
        } else {
            merged[count] = all[i];
            count++;
        }
    }
    free(all);
    return (Result){ .intervals = merged, .count = count, .valid = true };
}

/*
 * Single pass in three phases:
 *   1. copy intervals that end before new_interval starts
 *   2. absorb every interval that overlaps new_interval
 *   3. copy the remaining intervals
 *
 * Time complexity: O(n)
 * Space complexity: O(n) for the output only
 */
Result insert_merge_interval_continuous_merging(const Interval *intervals,
                                                int n,
                                                const Interval *new_interval)
{
    Interval *output = NULL;
    Interval current;
    int i = 0;
    int count = 0;

    if (!valid_input(intervals, n, new_interval)) {
        return invalid_result();
    }
    output = malloc((size_t) (n + 1) * sizeof(Interval));
    if (output == NULL) {
        return invalid_result();
    }
    current = *new_interval;
    while (i < n && intervals[i].end < current.start) {
        output[count] = intervals[i];
        count++;
        i++;
    }
    while (i < n && intervals[i].start <= current.end) {
        current.start = min_int(current.start, intervals[i].start);
        current.end = max_int(current.end, intervals[i].end);
        i++;
    }
    output[count] = current;
    count++;
    while (i < n) {
        output[count] = intervals[i];
        count++;
        i++;
    }
    return (Result){ .intervals = output, .count = count, .valid = true };
}

/* **********************************************************************
 * Test Harness
 * **********************************************************************/

typedef Result (*InsertAlgorithm)(const Interval *intervals, int n,
                                  const Interval *new_interval);

typedef struct MethodCase {
    const char *name;
    InsertAlgorithm algorithm;
} MethodCase;

typedef struct TestCase {
    const char *id;
    const Interval *intervals;
    int n;
    Interval new_interval;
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
        Result actual = method->algorithm(tests[i].intervals, tests[i].n,
                                          &tests[i].new_interval);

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
static int reference_insert(const Interval *intervals, int n,
                            const Interval *new_interval, Interval *out)
{
    bool covered[1024];
    int count = 0;

    memset(covered, 0, sizeof(covered));
    for (int i = 0; i < n; i++) {
        for (int c = 2 * intervals[i].start; c <= 2 * intervals[i].end; c++) {
            covered[c] = true;
        }
    }
    for (int c = 2 * new_interval->start; c <= 2 * new_interval->end; c++) {
        covered[c] = true;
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

static int build_random_intervals(Interval *out, unsigned int *seed)
{
    int count = 0;
    int cursor = 0;

    *seed = *seed * 1103515245U + 12345U;
    count = (int) (*seed % 9U);
    for (int i = 0; i < count; i++) {
        *seed = *seed * 1103515245U + 12345U;
        out[i].start = cursor + 1 + (int) (*seed % 5U);
        *seed = *seed * 1103515245U + 12345U;
        out[i].end = out[i].start + (int) (*seed % 6U);
        cursor = out[i].end;
    }
    return count;
}

static int run_randomised_tests(const MethodCase *methods, int method_count,
                                int iterations)
{
    unsigned int seed = 20261213U;
    Interval intervals[16];
    Interval expected[16];

    print_separator();
    printf("Randomised Cross Checks\n");
    print_separator();
    for (int iteration = 1; iteration <= iterations; iteration++) {
        int n = build_random_intervals(intervals, &seed);
        Interval new_interval;
        int expected_count = 0;

        seed = seed * 1103515245U + 12345U;
        new_interval.start = (int) (seed % 60U);
        seed = seed * 1103515245U + 12345U;
        new_interval.end = new_interval.start + (int) (seed % 16U);
        expected_count = reference_insert(intervals, n, &new_interval,
                                          expected);
        for (int m = 0; m < method_count; m++) {
            Result actual = methods[m].algorithm(intervals, n, &new_interval);
            bool ok = actual.valid && actual.count == expected_count
                      && intervals_equal(actual.intervals, expected,
                                         expected_count);

            free(actual.intervals);
            if (!ok) {
                printf("FAILED: %s, iteration %d\n", methods[m].name,
                       iteration);
                print_intervals(intervals, n);
                printf(" + [%d, %d]\n", new_interval.start, new_interval.end);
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

static const Interval classic_in[] = { {1, 3}, {6, 9} };
static const Interval classic_out[] = { {1, 5}, {6, 9} };
static const Interval multi_in[] = { {1, 2}, {3, 5}, {6, 7}, {8, 10}, {12, 16} };
static const Interval multi_out[] = { {1, 2}, {3, 10}, {12, 16} };
static const Interval before_out[] = { {0, 1}, {3, 5}, {6, 9} };
static const Interval before_in[] = { {3, 5}, {6, 9} };
static const Interval after_in[] = { {1, 2}, {3, 4} };
static const Interval after_out[] = { {1, 2}, {3, 4}, {6, 7} };
static const Interval middle_out[] = { {1, 2}, {4, 5}, {7, 8} };
static const Interval middle_in[] = { {1, 2}, {7, 8} };
static const Interval touch_in[] = { {1, 2}, {5, 6} };
static const Interval touch_out[] = { {1, 6} };
static const Interval all_out[] = { {0, 20} };
static const Interval single_out[] = { {5, 5} };
static const Interval one_in[] = { {2, 4} };
static const Interval one_out[] = { {2, 6} };
static const Interval inside_out[] = { {1, 10} };
static const Interval inside_in[] = { {1, 10} };
static const Interval point_in[] = { {2, 2}, {4, 4} };
static const Interval point_out[] = { {2, 2}, {3, 3}, {4, 4} };
static const Interval unsorted_in[] = { {6, 9}, {1, 3} };
static const Interval overlap_in[] = { {1, 5}, {4, 8} };
static const Interval reversed_in[] = { {5, 1} };

static const TestCase tests[] = {
    { "A1", classic_in, 2, {2, 5}, classic_out, 2, true, "classic merge" },
    { "A2", multi_in, 5, {4, 8}, multi_out, 3, true, "merges several" },
    { "A3", before_in, 2, {0, 1}, before_out, 3, true, "before all" },
    { "A4", after_in, 2, {6, 7}, after_out, 3, true, "after all" },
    { "A5", middle_in, 2, {4, 5}, middle_out, 3, true, "between, no merge" },
    { "A6", touch_in, 2, {2, 5}, touch_out, 1, true, "touching endpoints" },
    { "A7", multi_in, 5, {0, 20}, all_out, 1, true, "covers everything" },
    { "A8", NULL, 0, {5, 5}, single_out, 1, true, "empty list" },
    { "A9", one_in, 1, {3, 6}, one_out, 1, true, "extends single interval" },
    { "A10", inside_in, 1, {3, 4}, inside_out, 1, true, "new inside old" },
    { "A11", point_in, 2, {3, 3}, point_out, 3, true, "point intervals" },
    { "E1", NULL, 1, {1, 2}, NULL, 0, false, "null with positive n" },
    { "E2", classic_in, -1, {1, 2}, NULL, 0, false, "negative n" },
    { "E3", classic_in, 2, {5, 2}, NULL, 0, false, "new start > end" },
    { "E4", unsorted_in, 2, {2, 4}, NULL, 0, false, "unsorted input" },
    { "E5", overlap_in, 2, {9, 10}, NULL, 0, false, "overlapping input" },
    { "E6", reversed_in, 1, {9, 10}, NULL, 0, false, "reversed interval" },
};

/* **********************************************************************
 * Main Test Suite
 * **********************************************************************/

int main(void)
{
    static const MethodCase methods[] = {
        { "Insert Then Merge", insert_merge_interval_insert_merge },
        { "Continuous Merging", insert_merge_interval_continuous_merging },
    };
    int method_count = (int) (sizeof(methods) / sizeof(methods[0]));
    int test_count = (int) (sizeof(tests) / sizeof(tests[0]));
    Result null_new = insert_merge_interval_insert_merge(NULL, 0, NULL);
    Result null_new2 = insert_merge_interval_continuous_merging(NULL, 0, NULL);

    printf("################ INSERT AND MERGE INTERVAL ################\n\n");
    for (int i = 0; i < method_count; i++) {
        run_tests(&methods[i], tests, test_count);
    }
    if (null_new.valid || null_new2.valid) {
        printf("FAIL: NULL new_interval accepted\n");
        return 1;
    }
    printf("PASS: NULL new_interval rejected by both methods\n\n");
    return run_randomised_tests(methods, method_count, 5000);
}
