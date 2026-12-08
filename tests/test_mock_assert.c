/*
 * Verifies that <cmocka_assert.h> redirects assert() to mock_assert(), and
 * that the documented mock_assert() declaration still matches cmocka.h.
 * Built with UNIT_TESTING defined, see tests/CMakeLists.txt.
 */

#include <cmocka.h>

/*
 * The legacy declaration from the mock_assert() docs. Projects copy it into
 * their own code. A "conflicting types" error here means the signature in
 * cmocka.h changed and breaks those projects.
 */
extern void mock_assert(const int result, const char* const expression,
                        const char * const file, const int line);

#include <cmocka_assert.h>

static void check_not_null(const void *ptr)
{
    /* A bare pointer, so a truncating (int) cast in assert() would show. */
    assert(ptr);
}

/* A true assertion does not fail the test. */
static void test_mock_assert_true(void **state)
{
    int value = 0;

    (void)state; /* unused */

    check_not_null(&value);
}

/* A false assertion inside expect_assert_failure() is caught. */
static void test_mock_assert_expected(void **state)
{
    (void)state; /* unused */

    expect_assert_failure(check_not_null(NULL));
}

/* A false assertion outside expect_assert_failure() fails the test. */
static void test_mock_assert_unexpected(void **state)
{
    (void)state; /* unused */

    check_not_null(NULL);
}

int main(void)
{
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_mock_assert_true),
        cmocka_unit_test(test_mock_assert_expected),
        cmocka_unit_test(test_mock_assert_unexpected),
    };

    return cmocka_run_group_tests(tests, NULL, NULL);
}
