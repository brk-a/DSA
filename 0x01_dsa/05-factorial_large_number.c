#include <limits.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LIMB_BASE 1000000000U
#define MAX_NUM 20000
#define MAX_STANDARD_NUM 20

typedef struct Result {
    char *value;
    bool valid;
} Result;

static Result invalid_result(void)
{
    return (Result){ .value = NULL, .valid = false };
}

static Result make_result(char *value)
{
    if (value == NULL) {
        return invalid_result();
    }
    return (Result){ .value = value, .valid = true };
}

static char *ull_to_string(unsigned long long number)
{
    char *text = malloc(21);

    if (text == NULL) {
        return NULL;
    }
    snprintf(text, 21, "%llu", number);
    return text;
}

/* ---------- Standard integer ---------- */

Result factorial_standard_iterative(int num)
{
    unsigned long long product = 1;

    if (num < 0) {
        return invalid_result();
    }
    for (int i = 2; i <= num; i++) {
        if (product > ULLONG_MAX / (unsigned long long) i) {
            return invalid_result();
        }
        product *= (unsigned long long) i;
    }
    return make_result(ull_to_string(product));
}

static bool recursive_helper(int num, unsigned long long *out)
{
    unsigned long long inner;

    if (num <= 1) {
        *out = 1;
        return true;
    }
    if (!recursive_helper(num - 1, &inner)) {
        return false;
    }
    if (inner > ULLONG_MAX / (unsigned long long) num) {
        return false;
    }
    *out = inner * (unsigned long long) num;
    return true;
}

Result factorial_standard_recursive(int num)
{
    unsigned long long product;

    if (num < 0 || num > MAX_STANDARD_NUM + 1) {
        return invalid_result();
    }
    if (!recursive_helper(num, &product)) {
        return invalid_result();
    }
    return make_result(ull_to_string(product));
}

/* ---------- Big integer: base 10^9 limbs ---------- */

typedef struct BigInt {
    uint32_t *limbs;
    size_t size;
    size_t capacity;
} BigInt;

static bool big_int_init(BigInt *big)
{
    big->capacity = 16;
    big->size = 1;
    big->limbs = malloc(big->capacity * sizeof(uint32_t));
    if (big->limbs == NULL) {
        return false;
    }
    big->limbs[0] = 1;
    return true;
}

static bool big_int_push(BigInt *big, uint32_t limb)
{
    uint32_t *grown;

    if (big->size == big->capacity) {
        grown = realloc(big->limbs, big->capacity * 2 * sizeof(uint32_t));
        if (grown == NULL) {
            return false;
        }
        big->limbs = grown;
        big->capacity *= 2;
    }
    big->limbs[big->size] = limb;
    big->size++;
    return true;
}

static bool big_int_multiply(BigInt *big, uint32_t factor)
{
    uint64_t carry = 0;
    uint64_t current;

    for (size_t i = 0; i < big->size; i++) {
        current = (uint64_t) big->limbs[i] * factor + carry;
        big->limbs[i] = (uint32_t) (current % LIMB_BASE);
        carry = current / LIMB_BASE;
    }
    while (carry > 0) {
        if (!big_int_push(big, (uint32_t) (carry % LIMB_BASE))) {
            return false;
        }
        carry /= LIMB_BASE;
    }
    return true;
}

static char *big_int_to_string(const BigInt *big)
{
    char *text = malloc(big->size * 9 + 1);
    size_t offset;

    if (text == NULL) {
        return NULL;
    }
    offset = (size_t) sprintf(text, "%u", (unsigned) big->limbs[big->size - 1]);
    for (size_t i = big->size - 1; i > 0; i--) {
        offset += (size_t) sprintf(text + offset, "%09u",
                                   (unsigned) big->limbs[i - 1]);
    }
    return text;
}

Result factorial_big_integer(int num)
{
    BigInt big;
    char *text = NULL;
    bool ok = true;

    if (num < 0 || num > MAX_NUM || !big_int_init(&big)) {
        return invalid_result();
    }
    for (int i = 2; ok && i <= num; i++) {
        ok = big_int_multiply(&big, (uint32_t) i);
    }
    if (ok) {
        text = big_int_to_string(&big);
    }
    free(big.limbs);
    return make_result(text);
}

/* ---------- Manual multiplication: one decimal digit per cell ---------- */

typedef struct Digits {
    unsigned char *data;
    size_t size;
    size_t capacity;
} Digits;

static bool digits_init(Digits *digits)
{
    digits->capacity = 64;
    digits->size = 1;
    digits->data = malloc(digits->capacity);
    if (digits->data == NULL) {
        return false;
    }
    digits->data[0] = 1;
    return true;
}

static bool digits_push(Digits *digits, unsigned char digit)
{
    unsigned char *grown;

    if (digits->size == digits->capacity) {
        grown = realloc(digits->data, digits->capacity * 2);
        if (grown == NULL) {
            return false;
        }
        digits->data = grown;
        digits->capacity *= 2;
    }
    digits->data[digits->size] = digit;
    digits->size++;
    return true;
}

static bool digits_multiply(Digits *digits, unsigned long factor)
{
    unsigned long carry = 0;
    unsigned long current;

    for (size_t i = 0; i < digits->size; i++) {
        current = digits->data[i] * factor + carry;
        digits->data[i] = (unsigned char) (current % 10);
        carry = current / 10;
    }
    while (carry > 0) {
        if (!digits_push(digits, (unsigned char) (carry % 10))) {
            return false;
        }
        carry /= 10;
    }
    return true;
}

static char *digits_to_string(const Digits *digits)
{
    char *text = malloc(digits->size + 1);

    if (text == NULL) {
        return NULL;
    }
    for (size_t i = 0; i < digits->size; i++) {
        text[i] = (char) ('0' + digits->data[digits->size - 1 - i]);
    }
    text[digits->size] = '\0';
    return text;
}

Result factorial_manual_multiplication(int num)
{
    Digits digits;
    char *text = NULL;
    bool ok = true;

    if (num < 0 || num > MAX_NUM || !digits_init(&digits)) {
        return invalid_result();
    }
    for (int i = 2; ok && i <= num; i++) {
        ok = digits_multiply(&digits, (unsigned long) i);
    }
    if (ok) {
        text = digits_to_string(&digits);
    }
    free(digits.data);
    return make_result(text);
}

/* ---------- Linked list: one decimal digit per node ---------- */

typedef struct Node {
    unsigned char digit;
    struct Node *next;
} Node;

typedef struct List {
    Node *head;
    Node *tail;
    size_t size;
} List;

static bool list_push(List *list, unsigned char digit)
{
    Node *node = malloc(sizeof(Node));

    if (node == NULL) {
        return false;
    }
    node->digit = digit;
    node->next = NULL;
    if (list->tail == NULL) {
        list->head = node;
    } else {
        list->tail->next = node;
    }
    list->tail = node;
    list->size++;
    return true;
}

static void list_free(List *list)
{
    Node *next;

    while (list->head != NULL) {
        next = list->head->next;
        free(list->head);
        list->head = next;
    }
    list->tail = NULL;
    list->size = 0;
}

static bool list_multiply(List *list, unsigned long factor)
{
    unsigned long carry = 0;
    unsigned long current;

    for (Node *node = list->head; node != NULL; node = node->next) {
        current = node->digit * factor + carry;
        node->digit = (unsigned char) (current % 10);
        carry = current / 10;
    }
    while (carry > 0) {
        if (!list_push(list, (unsigned char) (carry % 10))) {
            return false;
        }
        carry /= 10;
    }
    return true;
}

static char *list_to_string(const List *list)
{
    char *text = malloc(list->size + 1);
    size_t index = list->size;

    if (text == NULL) {
        return NULL;
    }
    text[list->size] = '\0';
    for (Node *node = list->head; node != NULL; node = node->next) {
        index--;
        text[index] = (char) ('0' + node->digit);
    }
    return text;
}

Result factorial_linked_list(int num)
{
    List list = { NULL, NULL, 0 };
    char *text = NULL;
    bool ok;

    if (num < 0 || num > MAX_NUM) {
        return invalid_result();
    }
    ok = list_push(&list, 1);
    for (int i = 2; ok && i <= num; i++) {
        ok = list_multiply(&list, (unsigned long) i);
    }
    if (ok) {
        text = list_to_string(&list);
    }
    list_free(&list);
    return make_result(text);
}

/* ---------- Tests ---------- */

typedef Result (*FactorialFn)(int num);

typedef struct MethodCase {
    const char *name;
    FactorialFn function;
} MethodCase;

typedef struct TestCase {
    const char *id;
    int num;
    const char *expected;
    bool expected_valid;
} TestCase;

static bool result_matches(Result actual, const TestCase *test)
{
    bool same = actual.valid == test->expected_valid;

    if (same && actual.valid) {
        same = strcmp(actual.value, test->expected) == 0;
    }
    return same;
}

static void run_tests(const MethodCase *method, const TestCase *tests,
                      int count)
{
    int passed = 0;

    printf("==== %s ====\n", method->name);
    for (int i = 0; i < count; i++) {
        Result actual = method->function(tests[i].num);

        if (result_matches(actual, &tests[i])) {
            passed++;
            printf("PASS %s (num = %d)\n", tests[i].id, tests[i].num);
        } else {
            printf("FAIL %s (num = %d): got %s, valid = %s\n", tests[i].id,
                   tests[i].num, actual.valid ? actual.value : "(none)",
                   actual.valid ? "true" : "false");
        }
        free(actual.value);
    }
    printf("\nResults: %d passed, %d failed, %d total\n\n", passed,
           count - passed, count);
}

static bool all_agree(int num, const MethodCase *methods, int count)
{
    Result first = methods[0].function(num);
    bool ok = first.valid;

    for (int m = 1; m < count; m++) {
        Result other = methods[m].function(num);

        ok = ok && other.valid && strcmp(first.value, other.value) == 0;
        free(other.value);
    }
    free(first.value);
    return ok;
}

static int run_cross_checks(const MethodCase *all, int all_count,
                            const MethodCase *big, int big_count)
{
    int failures = 0;
    unsigned int seed = 20261211U;

    printf("==== Cross-algorithm checks ====\n");
    for (int num = 0; num <= MAX_STANDARD_NUM; num++) {
        failures += !all_agree(num, all, all_count);
    }
    for (int num = MAX_STANDARD_NUM + 1; num <= 300; num++) {
        failures += !all_agree(num, big, big_count);
    }
    for (int i = 0; i < 5000; i++) {
        seed = seed * 1103515245U + 12345U;
        failures += !all_agree((int) (seed % 501U), big, big_count);
    }
    printf("Cross-check failures: %d\n\n", failures);
    return failures;
}

static int check_hundred_factorial(void)
{
    Result result = factorial_big_integer(100);
    int digit_sum = 0;
    size_t length = 0;

    if (!result.valid) {
        return 1;
    }
    for (const char *c = result.value; *c != '\0'; c++) {
        digit_sum += *c - '0';
        length++;
    }
    free(result.value);
    printf("100!: %zu digits, digit sum %d\n", length, digit_sum);
    return !(length == 158 && digit_sum == 648);
}

int main(void)
{
    static const TestCase standard_tests[] = {
        { "S1", 0, "1", true },
        { "S2", 1, "1", true },
        { "S3", 5, "120", true },
        { "S4", 10, "3628800", true },
        { "S5", 20, "2432902008176640000", true },
        { "S6", 21, NULL, false },
        { "S7", -1, NULL, false },
    };
    static const TestCase big_tests[] = {
        { "B1", 0, "1", true },
        { "B2", 1, "1", true },
        { "B3", 5, "120", true },
        { "B4", 20, "2432902008176640000", true },
        { "B5", 25, "15511210043330985984000000", true },
        { "B6", 30, "265252859812191058636308480000000", true },
        { "B7", 50, "30414093201713378043612608166064768844377641568960512000000000000", true },
        { "B8", -1, NULL, false },
        { "B9", MAX_NUM + 1, NULL, false },
    };
    static const MethodCase standard[] = {
        { "Standard Integer (iterative)", factorial_standard_iterative },
        { "Standard Integer (recursive)", factorial_standard_recursive },
    };
    static const MethodCase big[] = {
        { "Big Integer (base 10^9)", factorial_big_integer },
        { "Manual Multiplication", factorial_manual_multiplication },
        { "Linked List", factorial_linked_list },
    };
    static const MethodCase all[] = {
        { "Standard Integer (iterative)", factorial_standard_iterative },
        { "Standard Integer (recursive)", factorial_standard_recursive },
        { "Big Integer (base 10^9)", factorial_big_integer },
        { "Manual Multiplication", factorial_manual_multiplication },
        { "Linked List", factorial_linked_list },
    };
    int failures;

    for (int i = 0; i < 2; i++) {
        run_tests(&standard[i], standard_tests, 7);
    }
    for (int i = 0; i < 3; i++) {
        run_tests(&big[i], big_tests, 9);
    }
    failures = run_cross_checks(all, 5, big, 3);
    failures += check_hundred_factorial();
    return failures == 0 ? 0 : 1;
}
