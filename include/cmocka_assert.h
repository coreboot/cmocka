/*
 * Copyright 2026 Andreas Schneider <asn@cryptomilk.org>
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

/*
 * Redirect assert(3) to cmocka's mock_assert() in code under test.
 *
 * Include this header instead of <assert.h> in the modules you test. With
 * UNIT_TESTING defined, assert() calls mock_assert(), so tests can check
 * failed assertions with expect_assert_failure() instead of aborting.
 * NDEBUG has no effect then. Without UNIT_TESTING it is plain <assert.h>.
 *
 * Include it after any other header that pulls in <assert.h>; re-including
 * <assert.h> restores the standard assert().
 *
 * Guard the include so production builds do not need cmocka installed:
 *
 *     #ifdef UNIT_TESTING
 *     #include <cmocka_assert.h>
 *     #else
 *     #include <assert.h>
 *     #endif
 *
 *     void increment_value(int *value)
 *     {
 *         assert(value != NULL);
 *         (*value)++;
 *     }
 *
 * Build the module with -DUNIT_TESTING for the test binary.
 */

#ifndef CMOCKA_ASSERT_H_
#define CMOCKA_ASSERT_H_

/* Must come before the #undef below, or it would restore assert() later. */
#include <assert.h>

#ifdef UNIT_TESTING

#ifdef __cplusplus
extern "C" {
#endif

/* The type of line must stay int, see mock_assert() in cmocka.h. */
void mock_assert(const int result,
                 const char *const expression,
                 const char *const file,
                 const int line);

#ifdef __cplusplus
} /* extern "C" */
#endif

#undef assert
/* Not (int)(expression): that truncates pointers on LP64. */
#define assert(expression) \
    mock_assert(((expression) ? 1 : 0), #expression, __FILE__, __LINE__)

#endif /* UNIT_TESTING */

#endif /* CMOCKA_ASSERT_H_ */
