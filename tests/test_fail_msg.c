/*
 * Verifies that fail_msg() compiles and reports its message in strict ISO C
 * mode (-std=c99 -Wpedantic), where GNU variadic macro extensions are not
 * available. See the strict-mode compile options in tests/CMakeLists.txt.
 */

#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <stdint.h>

#include <cmocka.h>

/* fail_msg() with only a format string, no variadic arguments. */
static void test_fail_msg_no_args(void **state)
{
    (void)state; /* unused */

    fail_msg("Out of memory");
}

/* fail_msg() with a format string and variadic arguments. */
static void test_fail_msg_with_args(void **state)
{
    (void)state; /* unused */

    fail_msg("Failed with %s %d", "code", 42);
}

int main(void)
{
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_fail_msg_no_args),
        cmocka_unit_test(test_fail_msg_with_args),
    };

    return cmocka_run_group_tests(tests, NULL, NULL);
}
