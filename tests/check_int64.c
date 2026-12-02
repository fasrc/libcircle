#include <check.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <mpi.h>
#include "libcircle.h"
#include "token.h"

/* larger than both INT32_MAX and UINT32_MAX; truncates to 5 if narrowed */
#define BIG_COUNT (INT64_C(4294967296) + 5)

static void single_rank_state(CIRCLE_state_st* st)
{
    memset(st, 0, sizeof(*st));
    st->comm = MPI_COMM_WORLD;
    CIRCLE_tree_init(0, 1, 2, st->comm, &st->tree);
}

START_TEST(test_reduce_sync_64bit_count)
{
    CIRCLE_init(0, NULL, CIRCLE_DEFAULT_FLAGS);

    CIRCLE_state_st st;
    single_rank_state(&st);

    CIRCLE_reduce_sync(&st, BIG_COUNT);
    ck_assert_int_eq(st.reduce_buf[1], BIG_COUNT);

    CIRCLE_tree_free(&st.tree);
    CIRCLE_finalize();
}
END_TEST

START_TEST(test_reduce_check_64bit_count)
{
    CIRCLE_init(0, NULL, CIRCLE_DEFAULT_FLAGS);

    CIRCLE_state_st st;
    single_rank_state(&st);

    /* first call starts the reduction, second completes it on the root */
    CIRCLE_reduce_check(&st, BIG_COUNT, 0);
    ck_assert_int_eq(st.reduce_outstanding, 1);
    CIRCLE_reduce_check(&st, BIG_COUNT, 0);
    ck_assert_int_eq(st.reduce_outstanding, 0);
    ck_assert_int_eq(st.reduce_buf[1], BIG_COUNT);

    CIRCLE_tree_free(&st.tree);
    CIRCLE_finalize();
}
END_TEST

Suite*
check_int64_suite(void)
{
    Suite* s = suite_create("check_int64");
    TCase* tc_core = tcase_create("Core");

    tcase_add_test(tc_core, test_reduce_sync_64bit_count);
    tcase_add_test(tc_core, test_reduce_check_64bit_count);

    suite_add_tcase(s, tc_core);

    return s;
}

int
main(void)
{
    int number_failed;

    Suite* s = check_int64_suite();
    SRunner* sr = srunner_create(s);

    srunner_run_all(sr, CK_NORMAL);
    number_failed = srunner_ntests_failed(sr);
    srunner_free(sr);

    return (number_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}

/* EOF */
