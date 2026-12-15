#include <stdio.h>
#include "circbuf.h"

static int checks   = 0;
static int failures = 0;

/* If the condition is false, print the line number and count a failure */
#define CHECK(cond)                                              \
    do {                                                         \
        checks++;                                                \
        if (!(cond)) {                                           \
            printf("FAIL line %d: %s\n", __LINE__, #cond);       \
            failures++;                                          \
        }                                                        \
    } while (0)

int main(void)
{
    uint8_t store[3];
    circbuf_t cb;
    uint8_t out = 0;

    /* Bad input must be rejected */
    CHECK(cb_init(NULL, store, 3) == CB_ERR_NULL);
    CHECK(cb_init(&cb, NULL, 3) == CB_ERR_NULL);
    CHECK(cb_init(&cb, store, 0) == CB_ERR_NULL);

    /* Fresh buffer: head=0 tail=0 count=0 */
    CHECK(cb_init(&cb, store, 3) == CB_OK);
    CHECK(cb_is_empty(&cb) == 1);
    CHECK(cb_is_full(&cb) == 0);
    CHECK(cb_count(&cb) == 0);
    CHECK(cb_pop(&cb, &out) == CB_ERR_EMPTY);

    /* Fill it: 7, 8, 9 (head wraps from 2 to 0) */
    CHECK(cb_push(&cb, 7) == CB_OK);
    CHECK(cb_push(&cb, 8) == CB_OK);
    CHECK(cb_push(&cb, 9) == CB_OK);
    CHECK(cb.head == 0);
    CHECK(cb_count(&cb) == 3);
    CHECK(cb_is_full(&cb) == 1);

    /* Pushing into a full buffer fails and changes nothing */
    CHECK(cb_push(&cb, 5) == CB_ERR_FULL);
    CHECK(cb_count(&cb) == 3);

    /* Pop 7, then push 5 into the freed slot (the wrap-around) */
    CHECK(cb_pop(&cb, &out) == CB_OK);
    CHECK(out == 7);
    CHECK(cb_push(&cb, 5) == CB_OK);
    CHECK(cb.head == 1);
    CHECK(cb_count(&cb) == 3);

    /* Remaining pops must come out in order: 8, 9, 5 */
    CHECK(cb_pop(&cb, &out) == CB_OK);
    CHECK(out == 8);
    CHECK(cb_pop(&cb, &out) == CB_OK);
    CHECK(out == 9);
    CHECK(cb_pop(&cb, &out) == CB_OK);
    CHECK(out == 5);

    /* Now empty again */
    CHECK(cb_is_empty(&cb) == 1);
    CHECK(cb_pop(&cb, &out) == CB_ERR_EMPTY);

    /* NULL pointers in push/pop */
    CHECK(cb_push(NULL, 1) == CB_ERR_NULL);
    CHECK(cb_pop(&cb, NULL) == CB_ERR_NULL);

    /* Free space: buffer is empty here, capacity 3 */
    CHECK(cb_free_space(&cb) == 3);
    CHECK(cb_push(&cb, 1) == CB_OK);
    CHECK(cb_free_space(&cb) == 2);
    CHECK(cb_push(&cb, 2) == CB_OK);
    CHECK(cb_push(&cb, 3) == CB_OK);
    CHECK(cb_free_space(&cb) == 0);
    CHECK(cb_free_space(NULL) == 0);

    if (failures == 0) {
        printf("All tests passed (%d checks)\n", checks);
        return 0;
    }
    printf("%d of %d checks FAILED\n", failures, checks);
    return 1;
}
